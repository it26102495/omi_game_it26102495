#include<stdio.h>
#include<string.h>
#include "card.h"
#include "player1.h"
#include "player2.h"
#include "player3.h"
#include "player4.h"
#include "log.h"
#include "game.h"

int playing_game(void) //this function controls the omi game
{
    int select,card_remain;
    card deck[32], player[4][8], played_card[4];
    int winning_players_number;
    int leading_player,current_player;
    int team1_tricks,team2_tricks;
    int trump_selecting_player,trump_selecting_team;
    int deal_number;
    int team1_points = 0,team2_points = 0;
    int draw = 0;
    char trump[10],leading_suit[9];
    FILE *omi_game_log;

    omi_game_log = fopen("omi_game_log.txt","a"); // open the log file to save the game activities

    if(omi_game_log == NULL) //check whether the log file is opened correctly.
    {
        printf("\n ERROR !! opening OMI game log file \n");
        return 1;
    }

    logging_game_start(omi_game_log);

    printf("\n........................................\n");
    printf("       LETS START THE OMI GAME !!\n");
    printf("........................................\n");

    trump_selecting_player = 1; //player 1 will select the trump in the first deal
    deal_number = 1;

    while(team1_points < 10 && team2_points < 10) //game will continue until one team reaches 10 points
    {
        logging_deal_start(omi_game_log,deal_number);

        printf("\n........................................\n");
        printf("                 DEAL %d\n",deal_number);
        printf("........................................\n");

        initializing_card_deck(deck);// create the deck,shuffle and distribute first 4 cards.

        shuffling_card_deck(deck);

        distributing_card(deck,player);

        printf("Deck initialized successfully!\n");
        printf("First four cards distributed!\n");

        printf("\n          YOUR FIRST FOUR CARDS\n");
        printf("........................................\n");

        display_player1_first_four_card(player);

        if(trump_selecting_player == 1 || trump_selecting_player == 3) // find which team is going to select the trump.
        {
            trump_selecting_team = 1;
        }
        else
        {
            trump_selecting_team = 2;
        }

        printf("\nTrump selecting team   : Team %d\n",trump_selecting_team);
        printf("Trump selecting player : Player %d\n",trump_selecting_player);

        if(trump_selecting_player == 1) //player1 can select the trump from keyboard keys.
        {
            trump_selection(trump);
        }
        else // other players will select the trump automatically .
        {
            automating_trump_selection(player,trump_selecting_player,trump);
            printf("Player %d selected %s as the trump\n",trump_selecting_player,trump);
        }

        logging_trump_selection(omi_game_log,trump_selecting_player,trump_selecting_team,trump);

        distributing_remaining_card(deck,player);//distribute the remaining cards after selecting the trump

        printf("\nRemaining cards distributed!\n");

        card_remain = 8;

        if(storing_player3_cards(player,card_remain) == 0) //store all 8 cards of partner in the file
        {
            printf("\n There is an error in storing player 3 cards !!\n");
            fclose(omi_game_log);
            return 1;
        }

        leading_player = trump_selecting_player;// trump selecting player will lead the first trick
        team1_tricks = 0; //reset the trick counts at the beginning of each deal
        team2_tricks = 0;

        while(card_remain > 0) //repeat until all 8 tricks are completed
        {
            printf("\n........................................\n");
            printf("              TRICK %d OF 8\n",9 - card_remain);
            printf("........................................\n");

            printf("Trump          : %s\n",trump);
            printf("Leading player : Player %d\n",leading_player);
            printf("........................................\n");

            winning_players_number = 0;
            current_player = leading_player; //start the trick from the leading player

            logging_trick_start(omi_game_log,card_remain,leading_player);

            for(int round=0;round<4;round++) //this loop is used to play one card from each player
            {
                if(current_player == 1) //player1  will select the card by themselves.
                {
                    printf("\n              YOUR TURN\n");
                    printf("........................................\n");
                    printf("Your cards (%d)\n\n",card_remain);

                    display_player1_card(player,card_remain);

                    printf("........................................\n");

                    do //repeat until the  player selects a valid card
                    {
                        select = player1_card_selection(card_remain);

                        if(round == 0) //leading player can select any card
                        {
                            break;
                        }

                        if(check_leading_suit(player,current_player,card_remain,leading_suit) == 0)
                        {
                            break;
                        }

                        if(strcmp(player[0][select - 1].suit,leading_suit) == 0)//check whether the selected card follows the leading suit
                        {
                            break;
                        }

                        printf("\nInvalid Card! You must follow the leading suit : %s\n",leading_suit);

                    }while(1);

                    played_card[0] = player[0][select - 1];// save the selected card before removing it

                    printf("\nPlayer 1 played : %s %s\n",played_card[0].suit,played_card[0].rank);

                    printf("\nRemaining cards in your hand : %d\n",card_remain - 1);
                    printf("........................................\n");

                    player1_card_remove_after_selection(player,select,card_remain);//remove the played card from player 1 hand.

                    printf("........................................\n");
                }
                else if(current_player == 2) //player 2 will select the card automatically
                {
                    select = team2_players_card_selection(player,current_player,card_remain,played_card,leading_player,round,trump,leading_suit);

                    played_card[1] = player[1][select - 1];

                    printf("Player 2 played : %s %s\n",played_card[1].suit,played_card[1].rank);

                    player2_card_remove_after_selection(player,select,card_remain);
                }
                else if(current_player == 3) //player 3 is our partner
                {
                    if(reading_player3_cards(player,card_remain) == 0) //read the remaining cards of player 3 from the file
                    {
                        printf("\n There is an error in reading player 3 card , therefore game stopped !! \n");

                        logging_player3_file_error(omi_game_log);

                        fclose(omi_game_log);

                        return 1;
                    }

                    //select a card automatically for our partner.
                    select = player3_card_selection(player,card_remain,played_card,leading_player,round,trump,leading_suit);

                    played_card[2] = player[2][select - 1];

                    printf("Player 3 played : %s %s\n",played_card[2].suit,played_card[2].rank);

                    player3_card_remove_after_selection(player,select,card_remain);

                    if(storing_player3_cards(player,card_remain - 1) == 0) //update the file after removing the played card
                    {
                        printf("\n There is an error in updating player 3 cards !! \n");

                        fclose(omi_game_log);

                        return 1;
                    }
                }
                else if(current_player == 4) // player 4 will select the card automatically
                {
                    select = team2_players_card_selection(player,current_player,card_remain,played_card,leading_player,round,trump,leading_suit);

                    played_card[3] = player[3][select - 1];

                    printf("Player 4 played : %s %s\n",played_card[3].suit,played_card[3].rank);

                    player4_card_remove_after_selection(player,select,card_remain);
                }

                logging_played_card(omi_game_log,current_player,played_card); // save the card played by the current player in the log

                if(round == 0) // first played card suit will become the leading suit
                {
                    strcpy(leading_suit,played_card[current_player - 1].suit);

                    printf("Leading suit    : %s\n",leading_suit);

                    logging_leading_suit(omi_game_log,leading_suit);
                }

                fflush(omi_game_log); //write the pending log data into file

                current_player = current_player + 1;//move to the next player

                if(current_player > 4) //after player 4 move back to player1
                {
                    current_player = 1;
                }
            }

            printf("\n........................................\n");
            printf("              TRICK RESULT\n");
            printf("........................................\n");

            //display all 4 cards played in the current trick
            for(int i=0;i<4;i++)
            {
                printf("Player %d : %-9s %s\n",i+1,played_card[i].suit,played_card[i].rank);
            }

            winning_players_number = trick_winner_function(played_card,trump,leading_suit);//find which player won the current trick

            printf("........................................\n");
            printf("Leading suit : %s\n",leading_suit);
            printf("Trump        : %s\n",trump);
            printf("Winner       : Player %d\n",winning_players_number);

            logging_trick_winner(omi_game_log,winning_players_number);

            if(winning_players_number == 1 || winning_players_number == 3)//increase the trick count of the winning team
            {
                team1_tricks = team1_tricks + 1;
            }
            else if(winning_players_number == 2 || winning_players_number == 4)
            {
                team2_tricks = team2_tricks + 1;
            }

            printf("........................................\n");
            printf("Team 1 tricks : %d\n",team1_tricks);
            printf("Team 2 tricks : %d\n",team2_tricks);
            printf("........................................\n");

            logging_team_tricks(omi_game_log,team1_tricks,team2_tricks);

            leading_player = winning_players_number; // winner of this trick will lead the next trick

            card_remain = card_remain - 1;// reduce the remaining card count after each trick
        }

        // display the total tricks won by each team after 8 tricks
        printf("\n........................................\n");
        printf("              DEAL %d RESULT\n",deal_number);
        printf("........................................\n");
        printf("Team 1 tricks : %d\n",team1_tricks);
        printf("Team 2 tricks : %d\n",team2_tricks);

        logging_final_deal_points(omi_game_log,team1_tricks,team2_tricks);

        if(team1_tricks > team2_tricks)// if team 1 has more tricks , team1 wins the deal
        {
            printf("\n      TEAM ONE WINS THE DEAL !!!\n");

            logging_deal_winner(omi_game_log,1);

            team1_points = team1_points + calculating_deal_points(1,trump_selecting_team,draw);// cal and add the points to team 1

            draw = 0;
        }
        else if(team2_tricks > team1_tricks)// if team 2 has more tricks ,team 2 wins the deal
        {
            printf("\n      TEAM TWO WINS THE DEAL !!!\n");

            logging_deal_winner(omi_game_log,2);

            team2_points = team2_points + calculating_deal_points(2,trump_selecting_team,draw);// cal and add the points to team 2

            draw = 0;
        }
        else // if both teams have 4 tricks , the deal is a draw
        {
            printf("\n        THE DEAL IS A DRAW !!!\n");

            //  store 1  to identify that the previous deal was a draw
            draw = 1;

            printf("Winner of next deal gets 2 points.\n");

            logging_deal_winner(omi_game_log,0);
        }

        // display the current total points of both teams
        printf("\n........................................\n");
        printf("              GAME SCORES\n");
        printf("........................................\n");
        printf("Team 1 points : %d / 10\n",team1_points);
        printf("Team 2 points : %d / 10\n",team2_points);
        printf("........................................\n");

        logging_game_scores(omi_game_log,team1_points,team2_points);

        trump_selecting_player = trump_selecting_player + 1;// next player will select the trump in the next deal

        if(trump_selecting_player > 4)//after player4 ,player 1 will select the trump again
        {
            trump_selecting_player = 1;
        }

        deal_number = deal_number + 1;// increase the deal number after completing each deal
    }

    logging_final_game_points(omi_game_log,team1_points,team2_points);// save the final points of both teams in the log file

    printf("\n........................................\n");
    printf("            FINAL GAME RESULT\n");
    printf("........................................\n");
    printf("Team 1 final points : %d\n",team1_points);
    printf("Team 2 final points : %d\n",team2_points);
    printf("........................................\n");

    if(team1_points >= 10)// check which team reached 10 points and won the game
    {
        printf("\n       TEAM 1 IS THE WINNER !!!\n");

        logging_game_winner(omi_game_log,1);

        team1_points = 0;//reset the points and draw value
        team2_points = 0;
        draw = 0;
    }
    else if(team2_points >= 10)
    {
        printf("\n       TEAM 2 IS THE WINNER !!!\n");

        logging_game_winner(omi_game_log,2);// record that the game is completed

        team1_points = 0;
        team2_points = 0;
        draw = 0;
    }

    printf("\n........................................\n");
    printf("            END OF OMI GAME\n");
    printf("........................................\n");

    logging_game_end(omi_game_log);

    fclose(omi_game_log); // close the log file aftfer completing the game.

    return 0;
}
