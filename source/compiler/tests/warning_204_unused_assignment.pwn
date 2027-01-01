Discard(a, b)
    if (a)
    {
        b = 2;
        return 1;
    }
    else
        return b;

main()
    return Discard(0, 42);
