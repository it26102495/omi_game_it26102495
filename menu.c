#include<stdio.h>
#include "menu.h"
int main_menu(void) // this function is used to display the main menu.
{
	int select;
	printf("\n         OMI GAME         \n");
	printf("1.Play\n");
	printf("2.Instructions\n");
	printf("3.Quit\n");
	printf("\nEnter 1,2,3 to play,check instructions,quit : ");
	while(scanf("%d",&select) != 1) // check wether the player entered a number.
	{
		while(getchar() != '\n') // remove the wrong input entered by the player.
		{
		}
		printf("Invalid input ! Enter a number : ");
	}
	return select; // return the option selected by the player.
}
void instruction(void) // this function shows the instructions of the omi_game
{
	int select;
	printf("\n        OMI GAME          \n");
	printf("\n1.OMI is a trick-talking card game played by four players using 32-card deck.\n");
	printf("2.Player 1 and 3 are in team no:1\n");
	printf("3.Player 2 and 4 are in team no:2\n");
	printf("4.Each player receive 8 cards\n");
	printf("5.The team with highest score wins the game\n ");
        printf("\n   NOW ARE YOU READY TO PLAY !!   \n");
	do // repeat until the player enters 0 to go back
	{
		printf("\nPress no:0 to go back :  ");
		while(scanf("%d",&select) != 1) // check wether the entered input is a number.
		{
			while(getchar() != '\n')
			{
			}
                  	printf("Invalid input! Enter a number : ");
		}
	}while(select != 0 );
	
}

