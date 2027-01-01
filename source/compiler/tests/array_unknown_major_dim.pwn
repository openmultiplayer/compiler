#include <console>

new plain[][2] = {{1,2},{3,4},{5,6}};
new known[2][3][2] = {{{1,2},{3,4},...},{{10,20},...}};
new unknown[][3][2] = {{{1,2},{3,4},...},{{10,20},...}};

main()
{
	new sum = 0;
	for (new i = 0; i < sizeof(plain); i++)
		sum = sum * 100 + plain[i][0] * 10 + plain[i][1];
	printf("%d", sum);
	for (new i = 0; i < sizeof(known); i++)
		for (new j = 0; j < sizeof(known[]); j++)
			printf("%d %d %d %d", known[i][j][0], known[i][j][1], unknown[i][j][0], unknown[i][j][1]);
}
