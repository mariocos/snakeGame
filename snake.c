/****************************************/
/*      (\__/)                          */
/*      (o^.^)                          */
/*     z(_(")_(")_                      */
/*                                      */
/*   Mariocos: minishell revamped       */
/****************************************/

#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

uint8_t map[5][5] = {0};
char direction;
uint8_t headI, headJ = 0;
uint8_t snakeSz = 1;
uint8_t fruitsInMap = 0;

void gameOver()
{
	write(1, "GAME OVER :(\n", 13);
	exit(1);
}

void clear()
{
#if defined(_WIN32) || defined(_WIN64)
system("cls"); // Windows
#else
system("clear"); // Linux / macOS
#endif
}

void gametick()
{
	if (direction == 'w')
	{
		if (headI == 0 || map[headI - 1][headJ] & 0x3F)
			gameOver();
		headI--;
	}
	else if (direction == 's')
	{
		if (headI == 4 || map[headI + 1][headJ] & 0x3F)
			gameOver();
		headI++;
	}
	else if (direction == 'a')
	{
		if (headJ == 0 || map[headI][headJ - 1] & 0x3F)
			gameOver();
		headJ--;
	}
	else if (direction == 'd')
	{
		if (headJ == 4  || map[headI][headJ + 1] & 0x3F)
			gameOver();
		headJ++;
	}

	if (map[headI][headJ] == 0x40)
	{
		fruitsInMap--;
		snakeSz++;
	}
	
	map[headI][headJ] = snakeSz + 1;
	
	if (snakeSz == 25)
	{
		write(1, "YOU WON!\n", 9);
		exit(0);
	}
		
	uint8_t fruitTarget = rand() % (25 - fruitsInMap - snakeSz + 1);
	uint8_t fruitCount = 0;
	for (uint8_t i = 0; i < 5 ; i++)
	{
		for (uint8_t j = 0 ; j < 5 ; j++)
		{
			if (map[i][j] & 0x3F)
				map[i][j]--;
			else if (fruitCount == fruitTarget && fruitsInMap < 2)
			{
				fruitsInMap++;
				map[i][j] = 0x40;
			}
			fruitCount++;
		}
	}
}

void printMap()
{
	write(1, "------map-----\n", 15);
	for (int i = 0 ; i < 5 ; i++)
	{
		for (int j = 0 ; j < 5 ; j++)
		{
			if (map[i][j] & 0x40)
				write(1, " f ", 3);
			else if (map [i][j] & 0x3F && map[i][j] == snakeSz)
				write(1, "[:)", 3);
			else if (map [i][j] & 0x3F)
				write(1, "[S]", 3);
			else
				write(1, " . ", 3);
		}
		write(1, "\n", 1);
	}
}

int main(void)
{
	int bts;
    srand((unsigned int)time(NULL));

	map[0][0] = 0x01;
	clear();
	printMap();
	while(1)
	{
		bts = read(0, &direction, 1);
		if (bts != 1 || (direction != 'd'  && direction != 's' && direction != 'a' && direction != 'w'))
			continue ;

		gametick();
		clear();
		printMap();
	}
}