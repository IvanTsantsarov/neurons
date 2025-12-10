def qdump__Array__float(d, value):
    print("Hello moases =====================")
    alloc = value["mData"].float()
    size = value["mSize"].float()
    d.putItemCount(size)
    if d.isExpanded():
        d.putArrayData(value["mData"], size, value.type[0])
