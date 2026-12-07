#include <stdio.h>
#include <stdlib.h>

#include <string.h>




//add song using malloc
//display forward
//display backward

//insert song at beginning
//insert song at end
//insert song at particular position
//search song by name or id
//delete any song by id or name







typedef struct song
{
    int id;
    char song_name[100];
    char artist[30];
    float duration;

    struct song *prev;
    struct song *next;
}song;



int main()
{
    int choice;
    song *head =NULL;
    song *tail =NULL;


    song *newsong;
    do
    {
    printf("\n1.add song\n2.display forward\n3.display backward\n4.exit\nenter the choice: ");
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:newsong=(song*)malloc(1*(sizeof(song)));

               if(newsong == NULL)
               {
                   printf("memory failed!");
                   return 1;
               }

               printf("Enter song ID: ");
               scanf("%d",&newsong->id);

               printf("enter the song name:");
               scanf(" %99[^\n]",newsong->song_name);

               printf("enter artist name:");
               scanf(" %29[^\n]",newsong->artist);

               printf("Enter duration: ");
               scanf("%f", &newsong->duration);

               newsong->prev=NULL;
               newsong->next=NULL;

               if(head==NULL && tail == NULL)
               {
                   head=newsong;
                   tail=newsong;
               }
               else
               {
                   newsong->prev=tail;
                   tail->next=newsong;
                   tail=newsong;
               }
               printf("\nsong added.");
               break;

        case 2: system("cls");
                if(head == NULL)
                {
                    printf("Playlist is empty");
                }
                else
                {
                    song *temp = head;

                    while( temp!=NULL)
                    {
                        printf("\nSong ID: %d\n", temp->id);
                        printf("Song Name: %s\n", temp->song_name);
                        printf("Artist: %s\n", temp->artist);
                        printf("Duration: %.2f\n", temp->duration);

                        // Move to next node
                        temp=temp->next;

                    }
                }
                break;


         case 3:   system("cls");
                    if(tail == NULL)
                    {
                        printf("Playlist is empty");
                    }
                    else
                    {
                        song *temp = tail;

                        while(temp!=NULL)
                        {

                            printf("\nSong ID: %d\n", temp->id);
                            printf("Song Name: %s\n", temp->song_name);
                            printf("Artist: %s\n", temp->artist);

                            // Move to prev
                            temp=temp->prev;
                        }
                    }
                    break;




         case 4: printf("close");
                 break;


         default:printf("Invalid choice!");
                 break;

       }
    }while(choice!=4);





    return 0;
}
