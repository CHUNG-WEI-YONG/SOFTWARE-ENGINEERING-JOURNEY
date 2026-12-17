import ast
import inspect
import sys

# 1. Target Code to be Tested & Pruned
def calculate_discount(price, is_member):
    if is_member:
        discounted = price * 0.8
        return discounted
    return price

def unused_large_function():
    # Never called during the test
    x = 10
    y = 20
    return x + y

class Execution_Tracer:
    def __init__(self,target_file):
        self.target_file=target_file
        self.executed_lines=set()

    def trace_calls(self,frame,event,args):
        if event=="line":
            code=frame.f_code
            if code.co_filename==self.target_file:
                self.executed_lines.add(frame.f_lineno)
        return self.trace_calls

    def __enter__(self):
        sys.settrace(self.trace_calls)
        return self

    def __exit__(self, exc_type, exc_val, exc_tb):
        sys.settrace(None)


def run_dynamic_slicing():
    file=__file__
    tracer=Execution_Tracer(target_file=file)
    with tracer:
        result=calculate_discount(100,is_member=True)
    print(f"[Dynamic Trace] Executed Lines: {sorted(tracer.executed_lines)}\n")

    with open(file, "r", encoding="utf-8") as f:
        source_code = f.read()

    source_lines=source_code.splitlines()
    tree=ast.parse(source_code)

    print("--- [Agent Context Output] ---")
    for node in tree.body:
        if isinstance(node, ast.FunctionDef):
            # Exclude tracer/runner infrastructure functions from the output
            if node.name in ["run_dynamic_slicing"]:
                continue

            node_lines = set(range(node.lineno, node.end_lineno + 1))
            executed_in_node = node_lines & tracer.executed_lines

            if executed_in_node:
                print(f"# Active Function: {node.name}() (Executed lines: {sorted(executed_in_node)})")
                # Slice and print the exact source text of this function
                func_text = "\n".join(source_lines[node.lineno - 1 : node.end_lineno])
                print(func_text)
                print()
            else:
                # Replace unexecuted functions with a lightweight signature stub
                args = [a.arg for a in node.args.args]
                print(f"def {node.name}({', '.join(args)}): ... # [Pruned: 0% coverage]\n")

if __name__ == "__main__":
    run_dynamic_slicing()

