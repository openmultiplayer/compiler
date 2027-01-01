enum Row
{
	pair[2],
	other
};

new data[Row];
new shortrow[Row:1];

Read(const values[2])
	return values[1];

main()
{
	data[other] = 71;
	Read(data[pair + Row:1]);
	Read(shortrow[pair]);
	Read(data[Row:0]);
	Read(data[other]);
	Read(data[pair][1]);
	Read(data[pair]++);
	Read(++data[pair]);
}
