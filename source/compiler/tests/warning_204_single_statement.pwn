native LogValue(const fmt[], ...);

Branch(a, b)
    if (a)
        return 0;
    else
    {
        LogValue("%d", b);
        return 1;
    }

Choose(a, b)
    switch (a)
    {
        case 1: return;
        default: LogValue("%d", b);
    }

main()
{
    Choose(0, 42);
    return Branch(0, 42);
}
