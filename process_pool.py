import multiprocessing
import traceback
from multiprocessing.pool import Pool

def _single_func_wrapper(func,*args,**kwargs):
    try:
        result=func(*args,**kwargs)
        return {
            "status":"success",
            "data":result,
            "error":None
        }
    except Exception as e:
        return {
            "status":"failed",
            "data":None,
            "error":f"Function error {e}"
        }

def create_production_pool(max_worker:int=8,max_task_per_child=10):
    if not max_worker:
        max_worker=multiprocessing.cpu_count()

    return Pool(processes=max_worker,maxtasksperchild=max_task_per_child)

