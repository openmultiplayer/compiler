enum Record { pair[2] };

Write(v[2])
	v[0] = 17;

Forward(const row[Record])
	Write(row[pair]);

main()
{
	new row[Record];
	Forward(row);
}
