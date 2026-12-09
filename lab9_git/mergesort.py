from heapq import merge

def merge_sort2(m):
    if len(m) <= 1:
        return m
    middle = len(m) // 2
    left = merge_sort2(m[:middle])
    right = merge_sort2(m[middle:])
    return list(merge(right, left))

def merge_sort4(m):
    if len(m) <= 4:
        return sorted(m)
    middle = len(m) // 2
    left_middle = middle // 2
    right_middle = middle + left_middle
    first = merge_sort4(m[:left_middle])
    second = merge_sort4(m[left_middle:middle])
    third = merge_sort4(m[middle:right_middle])
    last = merge_sort4(m[right_middle:])
    return list(merge(first, second, third, last))
