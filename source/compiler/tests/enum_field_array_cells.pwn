enum Row { scalar, rest[2] };
new data[Row];

One(const v[1])
	return v[0];

main()
{
	One(data[scalar]);
	One(data[Row:1]);
}
