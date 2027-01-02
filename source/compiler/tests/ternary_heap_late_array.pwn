#include <console>
#include <core>

Show(const result[], leak)
	printf("%s %d", result, leak);

Test(bool:x)
{
	new result[8], local[8] = "local";
	new space, left;
	space = heapspace();
	result = x ? Array() : local;
	left = heapspace();
	Show(result, space - left);
	result = x ? local : Array();
	left = heapspace();
	Show(result, space - left);
}

main()
{
	Test(true);
	Test(false);
}

// the first pass does not know yet that this function returns an array
Array()
{
	new a[8] = "array";
	return a;
}
