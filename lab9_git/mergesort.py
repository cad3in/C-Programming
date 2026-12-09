from heapq import merge


def merge_sort2(values):
    if len(values) <= 1:
        return list(values)
    middle = len(values) // 2
    left = merge_sort2(values[:middle])
    right = merge_sort2(values[middle:])
    return list(merge(left, right))


def merge_sort4(values):
    if len(values) <= 4:
        return sorted(values)
    middle = len(values) // 2
    left_middle = middle // 2
    right_middle = middle + left_middle
    first = merge_sort4(values[:left_middle])
    second = merge_sort4(values[left_middle:middle])
    third = merge_sort4(values[middle:right_middle])
    fourth = merge_sort4(values[right_middle:])
    return list(merge(first, second, third, fourth))


def merge_sort(values):
    return merge_sort2(values)
