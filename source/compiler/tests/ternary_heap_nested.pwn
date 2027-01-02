#include <console>
#include <core>

Show(const result[], leak)
	printf("%s %d", result, leak);

Array()
{
	new a[8] = "array";
	return a;
}

Test(bool:x, bool:y)
{
	new result[8], local[8] = "local";
	new space, left;
	space = heapspace();
	result = x ? (y ? Array() : local) : local;
	left = heapspace();
	Show(result, space - left);
	result = x ? local : y ? local : Array();
	left = heapspace();
	Show(result, space - left);
}

main()
{
	Test(true, true);
	Test(true, false);
	Test(false, true);
	Test(false, false);
}
