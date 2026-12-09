from heapq import merge

def merge_sort2(m):
    if len(m) <= 1:
        return m
    mid = len(m) // 2
    right = merge_sort2(m[mid:])
    left = merge_sort2(m[:mid])
    return list(merge(right, left))

def merge_sort4(m):
    if len(m) <= 4:
        return sorted(m)
    mid = len(m) // 2
    q1 = mid // 2
    q3 = mid + q1
    first = merge_sort4(m[:q1])
    second = merge_sort4(m[q1:mid])
    third = merge_sort4(m[mid:q3])
    fourth = merge_sort4(m[q3:])
    return list(merge(first, second, third, fourth))
