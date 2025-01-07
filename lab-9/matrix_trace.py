import numpy as np

def getTrace(data):
    """
    >>> getTrace([[1,2,3], [4, 5, 6], [7, 8, 9]])
    15
    >>> getTrace([[1, 2], [3,4], [5, 6]])
    5
    >>> getTrace([[1, 2, 3],[4, 5, 6]])
    6
    """
    matrix = np.array(data)
    ans = np.trace(matrix)
    return ans.tolist()
def main():
    filename = ""
    filename = input("filename")
    data = np.loadtxt(filename)
    print(getTrace(data))


if __name__ == "__main__":
    main()


