enum Record
{
	before,
	pair[2],
	single[1],
	after
};

new rows[2][Record];

Set(values[2])
{
	values[0] = 10;
	values[1] = 20;
}

Read(const values[2], length = sizeof(values))
	return length * 100 + values[0] + values[1];

One(const values[1])
	return values[0];

main()
{
	new index = 1;
	rows[index][before] = 3;
	rows[index][after] = 4;
	rows[index][single] = 5;
	Set(rows[index][pair]);
	return Read(rows[index][pair]) + One(rows[index][single])
		+ rows[index][before] + rows[index][after];
}
