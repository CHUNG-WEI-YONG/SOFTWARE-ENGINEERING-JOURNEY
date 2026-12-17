from typing import Optional, Iterator
from hello_agents import SimpleAgent, HelloAgentsLLM, Config, Message,ToolRegistry
import re

class MySimpleAgent(SimpleAgent):
    def __init__(self, name, llm, 
                 system_prompt:Optional[str] = None, 
                 config:Optional[Config] = None,
                 tool_registry:Optional['ToolRegistry']=None,enable_tool_calling:bool=True):
        super().__init__(name, llm, system_prompt, config)
        self.enable_tool_calling=enable_tool_calling
        self.tool_registry=tool_registry
        self.tool_callig=enable_tool_calling and self.tool_registry is not None
        print(f"✅ {name} 初始化完成，工具调用: {'启用' if self.enable_tool_calling else '禁用'}")

    def run(self,text:str,max_tool_iteration:int=3,**kwargs):
         print(f"🤖 {self.name} 正在处理: {text}")
         messages=[];
         system_prompt=self._get_enhanced_system_prompt()
         messages.append({"role":"system","content":system_prompt})

         for h in self._history:
             messages.append({"role":h.role,"content":h.content})

         messages.append({"role":"user","content":text})
         if not self.tool_callig:
             response=self.llm.invoke(messages=messages)
             self.add_message(Message(text,"user"))
             self.add_message(Message(response,"assistant"))
             print(f"{self.name} done  calling")
             return 
         return self._run_with_tools(messages,text,max_tool_iteration,**kwargs)

    def _get_enhanced_system_prompt(self):
        base_prompt = self.system_prompt or "你是一个有用的AI助手。"

        if not self.enable_tool_calling or not self.tool_registry:
            return base_prompt

        # 获取工具描述
        tools_description = self.tool_registry.get_tools_description()
        if not tools_description or tools_description == "暂无可用工具":
            return base_prompt

        tools_section = "\n\n## 可用工具\n"
        tools_section += "你可以使用以下工具来帮助回答问题:\n"
        tools_section += tools_description + "\n"

        tools_section += "\n## 工具调用格式\n"
        tools_section += "当需要使用工具时，请使用以下格式:\n"
        tools_section += "`[TOOL_CALL:{tool_name}:{parameters}]`\n"
        tools_section += "例如:`[TOOL_CALL:search:Python编程]` 或 `[TOOL_CALL:memory:recall=用户信息]`\n\n"
        tools_section += "工具调用结果会自动插入到对话中，然后你可以基于结果继续回答。\n"

        return base_prompt + tools_section

    def _run_with_tools(self,messages:list,text:str, max_iteration:int,**kwargs):
        current_iteration=0;
        final_rsp=""
        while current_iteration <max_iteration:
            response=self.llm.invoke(messages=messages,**kwargs)
            tool_call=self._parse_tool_calls(response)
            if tool_call:
                print(f"{len(tool_call)} is being called")
                tool_result=[]
                clean_rsp=response

                for call in tool_call:
                    tool_rsp=self._execute_tool(call["tool_name"],call["parameters"])
                    tool_result.append(tool_rsp)
                    clean_rsp=clean_rsp.replace(call["original"],"")
                messages.append({"role":"assistant","content":clean_rsp})
                tool_result_text="\n\n".join(tool_result)
                messages.append({"role":"user","content":f"工具执行结果:\n{tool_result_text}\n\n请基于这些结果给出完整的回答。"})
                current_iteration+=1
                continue
            final_rsp=response
            break
        if current_iteration >= max_iteration and not final_rsp:
            final_rsp = self.llm.invoke(messages, **kwargs)

        # 保存到历史记录
        self.add_message(Message(text, "user"))
        self.add_message(Message(final_rsp, "assistant"))
        print(f"✅ {self.name} 响应完成")

        return final_rsp



    def _parse_tool_calls(self, text: str) -> list:
        """解析文本中的工具调用"""
        pattern = r'\[TOOL_CALL:([^:]+):([^\]]+)\]'
        matches = re.findall(pattern, text)

        tool_calls = []
        for tool_name, parameters in matches:
            tool_calls.append({
                'tool_name': tool_name.strip(),
                'parameters': parameters.strip(),
                'original': f'[TOOL_CALL:{tool_name}:{parameters}]'
            })

        return tool_calls

    def _execute_tool(self, tool_name: str, parameters: str) -> str:
        """执行工具调用"""
        if not self.tool_registry:
            return f"❌ 错误:未配置工具注册表"

        try:
            # 智能参数解析
            if tool_name == 'calculator':
                # 计算器工具直接传入表达式
                result = self.tool_registry.execute_tool(tool_name, parameters)
            else:
                # 其他工具使用智能参数解析
                param_dict = self._parse_tool_parameters(tool_name, parameters)
                tool = self.tool_registry.get_tool(tool_name)
                if not tool:
                    return f"❌ 错误:未找到工具 '{tool_name}'"
                result = tool.run(param_dict)

            return f"🔧 工具 {tool_name} 执行结果:\n{result}"

        except Exception as e:
            return f"❌ 工具调用失败:{str(e)}"

    def _parse_tool_parameters(self, tool_name: str, parameters: str) -> dict:
        """智能解析工具参数"""
        param_dict = {}

        if '=' in parameters:
            # 格式: key=value 或 action=search,query=Python
            if ',' in parameters:
                # 多个参数:action=search,query=Python,limit=3
                pairs = parameters.split(',')
                for pair in pairs:
                    if '=' in pair:
                        key, value = pair.split('=', 1)
                        param_dict[key.strip()] = value.strip()
            else:
                # 单个参数:key=value
                key, value = parameters.split('=', 1)
                param_dict[key.strip()] = value.strip()
        else:
            # 直接传入参数，根据工具类型智能推断
            if tool_name == 'search':
                param_dict = {'query': parameters}
            elif tool_name == 'memory':
                param_dict = {'action': 'search', 'query': parameters}
            else:
                param_dict = {'input': parameters}

        return param_dict

    def stream_run(self,input_txt:str,**kwargs):
        print(f"🌊 {self.name} 开始流式处理: {input_txt}")
        messages=[]

        if self.system_prompt:
            messages.append({"role":"system","content":self.system_prompt})
        if self._history:
            for m in self._history:
                messages.append({"role":m.role,"content":m.content})
        messages.append({"role":"user","content":input_txt})
        rsp=""
        print("📝 实时响应: ", end="")
        for chunk in self.llm.stream_invoke(messages=messages,**kwargs):
            rsp+=chunk
            print(chunk,end="",flush=True)
            yield chunk

        print()

        self.add_message(Message(input_txt,"user"))
        self.add_message(Message(rsp,"assistant"))
        print(f"{self.name} done service")

    def add_tool(self,tool):
        if not self.tool_registry:
            self.tool_registry=ToolRegistry()
            self.enable_tool_calling=True
        self.tool_registry.register_tool(tool)
        print(f"{tool.name} is registered")

    def has_tools(self):
        return self.enable_tool_calling and self.tool_registry is not None

    def delete_tool(self,tool):
        if self.tool_registry:
            self.tool_registry.unregister(tool)
            return True
        return False

    def list_tools(self):
        if self.tool_registry:
            return self.tool_registry.list_tools()
        return []


