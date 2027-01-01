enum Axis { X, Y };
enum OtherAxis { Left, Right };
enum Record { point[Axis] };

new row[Record];

Other(const v[OtherAxis])
	return v[Right];

Longer(const v[3])
	return v[2];

Matrix(const v[1][2])
	return v[0][1];

main()
{
	Other(row[point]);
	Longer(row[point]);
	Matrix(row[point]);
}
