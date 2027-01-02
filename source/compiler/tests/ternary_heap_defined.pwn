// "Late" is not known yet in the first pass, so only the write pass sees the
// conditional expression
#if defined Late
Func(x)
	return x ? 5 : 0;
#else
Func(x)
	return x;
#endif

main()
	return Func(1);

stock Late() {}
