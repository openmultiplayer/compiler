Tag:operator+(Tag:a, Tag:b)
    return Tag:(_:a + _:b + 5);

main()
    return _:(GetValue() + GetValue());

Tag:GetValue()
    return Tag:42;
