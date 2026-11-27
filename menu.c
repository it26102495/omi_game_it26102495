#include<stdio.h>
#include "menu.h"
int main_menu(void)
{
	int select;
	printf("\n         OMI GAME         \n");
	printf("1.Play\n");
	printf("2.Instructions\n");
	printf("3.Quit\n");
	printf("\nEnter 1,2,3 to play,check instructions,quit : ");
	scanf("%d",&select);
	return select;
}
void instruction(void)
{
	int select;
	printf("\n        OMI GAME          \n");
	printf("\n1.OMI is a trick-talking card game played by four players using 32-card deck.\n");
	printf("2.Player 1 and 3 are in team no:1\n");
	printf("3.Player 2 and 4 are in team no:2\n");
	printf("4.Each player receive 8 cards\n");
	printf("5.The team with highest score wins the game\n ");
        printf("\n   NOW ARE YOU READY TO PLAY !!   \n");
	printf("\nPress no:0 to go back :  ");
	scanf("%d",&select);
}

