main()
    return _:(GetValue() + GetValue());

Tag:GetValue()
    return Tag:42;

Tag:operator+(Tag:a, Tag:b)
    return Tag:(_:a + _:b + 5);
