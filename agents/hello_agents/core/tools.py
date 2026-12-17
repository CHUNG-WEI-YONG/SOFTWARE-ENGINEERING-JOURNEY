from abc import ABC,abstractmethod


class ToolParameter:
    name:str
    description:str
    type:str
    required:bool=True
    default:any=None

class Tool(ABC):
    def __init__(self,name,description:str):
        super().__init__()
        self.description=description
        self.name=name
    @abstractmethod
    def run(self,parameters:dict[any,any]):
        pass

    @abstractmethod
    def get_param(self)->list[ToolParameter]:
        pass

    def to_openai_schema(self):
        parameters=self.get_param()
        properties={}
        required=[]
        for param in parameters:
            # 基础属性定义
            prop = {
                "type": param.type,
                "description": param.description
            }

            # 如果有默认值，添加到描述中（OpenAI schema 不支持 default 字段）
            if param.default is not None:
                prop["description"] = f"{param.description} (默认: {param.default})"

            # 如果是数组类型，添加 items 定义
            if param.type == "array":
                prop["items"] = {"type": "string"}  # 默认字符串数组

            properties[param.name] = prop

            # 收集必需参数
            if param.required:
                required.append(param.name)

        return {
            "type": "function",
            "function": {
                "name": self.name,
                "description": self.description,
                "parameters": {
                    "type": "object",
                    "properties": properties,
                    "required": required
                }
            }
        }


class ToolRegistry:
    def __init__(self):
        self._tools:dict[str,Tool]=[]
        self._func:dict[str,dict[str,any]]=[]

    def register_tool(self,name:str,tool:Tool):
        if tool.name in self._tools:
            print(f"The tool {tool.name} existed")

        self._tools[name]=tool
        print(f"Tool {tool.name} being registered")

    def register_func(self,name:str,description,func:callable[[str],str]):
        if name in self._func:
            print(f"The function {name} existed")
        self._func[name]={
            "description":description,
            "function":func
        }
        print(f"Function {name} being registered")

    def get_tools_descriptions(self):
        descriptions=[]
        for tool in self._tools.values():
            descriptions.append(f"- {tool.name}: {tool.description}")

    # 函数工具描述
        for name, info in self._functions.items():
            descriptions.append(f"- {name}: {info['description']}")

        return "\n".join(descriptions) if descriptions else "暂无可用工具"

    

