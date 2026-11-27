#include<stdio.h>
#include "menu.h"
int main(void)
{
	int select;
	do
	{
		select = main_menu();
		if(select == 1)
		{
			printf("\n   Lets Start The Game !!   \n");
			// games part will be update under this //
		}
		else if(select == 2 )
		{
			instruction();
		}
		else if (select == 3)
		{
			printf("\n   see you my friend   \n");
		}
		else
		{
			printf("\n   Error !!  you typed wrong number, try again   \n");
		}
	}while(select != 3);
	return 0;
}

	

