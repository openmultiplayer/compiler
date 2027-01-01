new values[512] = {0x7fffffff, ...};

main()
{
    if (values[0] == values[511])
        return 42;
    return 0;
}
