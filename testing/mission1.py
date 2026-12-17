def solve_case():
    x=int(input())
    num=list(map(int,input().split()))

    if len(num)!=x:
        return -1

    return sum(map(lambda y:y**4,filter(lambda x:x<0 , num)))

def solve_all(n):
    if n==0:
        return []

    result=solve_case()
    return [result]+solve_all(n-1)

    


def main():
    N=int(input())
    results=solve_all(N)
    print(*results, sep="\n")

if __name__ == "__main__":
    main()

    
