#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <conio.h>

// TODO 1: Add song using malloc
// TODO 2: Display forward
// TODO 3: Display backward
// TODO 4: Search song by name or ID
// TODO 5: Insert song at beginning
// TODO 6: Insert song at end
// TODO 7: Insert song at particular position
// TODO 8: Delete song by ID or name
// TODO 9: Next and Previous song using arrow keys
// TODO 10: Play/Pause with fake timer


typedef struct song
{
    int id;
    char song_name[100];
    char artist[30];
    float duration;

    struct song *prev;
    struct song *next;

} song;


// ADD SONG
void add_song(song **head, song **tail, song **current)
{
    song *newsong = malloc(sizeof(song));

    if(newsong == NULL)
    {
        printf("\nMemory allocation failed!");
        return;
    }

    printf("\nEnter Song ID: ");
    scanf("%d", &newsong->id);

    printf("Enter Song Name: ");
    scanf(" %99[^\n]", newsong->song_name);

    printf("Enter Artist Name: ");
    scanf(" %29[^\n]", newsong->artist);

    printf("Enter Duration in minutes: ");
    scanf("%f", &newsong->duration);

    newsong->prev = NULL;
    newsong->next = NULL;

    if(*head == NULL)
    {
        *head = newsong;
        *tail = newsong;
        *current = newsong;
    }
    else
    {
        newsong->prev = *tail;
        (*tail)->next = newsong;
        *tail = newsong;
    }

    printf("\nSong added successfully!");
}


// DISPLAY PLAYLIST
void display_playlist(song *head)
{
    song *temp = head;

    if(head == NULL)
    {
        printf("\nPlaylist is empty!");
        return;
    }

    printf("\n========== PLAYLIST ==========\n");

    while(temp != NULL)
    {
        printf("\nSong ID   : %d", temp->id);
        printf("\nSong Name : %s", temp->song_name);
        printf("\nArtist    : %s", temp->artist);
        printf("\nDuration  : %.2f minutes", temp->duration);

        printf("\n--------------------------------");

        temp = temp->next;
    }
}


// SEPARATE PLAYLIST SCREEN
void display_playlist_screen(song *head, song *current)
{
    system("cls");

    printf("\n====================================");
    printf("\n             PLAYLIST");
    printf("\n====================================");

    if(head == NULL)
    {
        printf("\n\nPlaylist is empty!");
    }

    song *temp = head;

    while(temp != NULL)
    {
        printf("\n\n");

        if(temp == current)
            printf("  >> NOW PLAYING <<");

        printf("\nSong ID   : %d", temp->id);
        printf("\nSong Name : %s", temp->song_name);
        printf("\nArtist    : %s", temp->artist);
        printf("\nDuration  : %.2f minutes", temp->duration);

        printf("\n------------------------------------");

        temp = temp->next;
    }

    printf("\n\nPress any key to return to player...");

    getch();
}


// SEARCH SONG
void search_song(song *head)
{
    int choice, id, found = 0;
    char name[100];

    song *temp = head;

    printf("\n1. Search by ID");
    printf("\n2. Search by Name");
    printf("\nEnter choice: ");

    scanf("%d", &choice);

    if(choice == 1)
    {
        printf("Enter Song ID: ");
        scanf("%d", &id);
    }
    else if(choice == 2)
    {
        printf("Enter Song Name: ");
        scanf(" %99[^\n]", name);
    }
    else
    {
        printf("\nInvalid choice!");
        return;
    }

    while(temp != NULL)
    {
        if(choice == 1 && temp->id == id)
            found = 1;

        else if(choice == 2 &&
                strcmp(temp->song_name, name) == 0)
            found = 1;

        if(found)
        {
            printf("\n\nSong Found!");

            printf("\nSong ID   : %d", temp->id);
            printf("\nSong Name : %s", temp->song_name);
            printf("\nArtist    : %s", temp->artist);
            printf("\nDuration  : %.2f", temp->duration);

            return;
        }

        temp = temp->next;
    }

    printf("\nSong not found!");
}


// NEXT SONG
void next_song(song **current, int *elapsed, int *playing)
{
    if(*current != NULL && (*current)->next != NULL)
    {
        *current = (*current)->next;

        *elapsed = 0;
        *playing = 1;
    }
}


// PREVIOUS SONG
void previous_song(song **current, int *elapsed, int *playing)
{
    if(*current != NULL && (*current)->prev != NULL)
    {
        *current = (*current)->prev;

        *elapsed = 0;
        *playing = 1;
    }
}


// PLAY / PAUSE
void play_pause(song *current, int *playing)
{
    if(current == NULL)
    {
        printf("\nPlaylist is empty!");
        return;
    }

    *playing = !(*playing);
}


// MUSIC PLAYER
void music_player(song **head, song **tail, song **current)
{
    int playing = 0;
    int elapsed = 0;
    int duration;
    int key;

    if(*current == NULL)
    {
        printf("\nPlaylist is empty!");
        return;
    }

    while(1)
    {
        system("cls");

        printf("\n========================================");
        printf("\n              MUSIC PLAYER");
        printf("\n========================================");

        printf("\n\nNOW PLAYING");

        printf("\n\n%s", (*current)->song_name);
        printf("\n%s", (*current)->artist);

        duration = (int)((*current)->duration * 60);

        if(duration <= 0)
            duration = 1;

        printf("\n\n%02d:%02d / %02d:%02d",
               elapsed / 60,
               elapsed % 60,
               duration / 60,
               duration % 60);

        // PROGRESS BAR

        int progress = (elapsed * 30) / duration;

        printf("\n\n[");

        for(int i = 0; i < 30; i++)
        {
            if(i < progress)
                printf("=");
            else
                printf("-");
        }

        printf("]");

        printf("\n\n========================================");

        printf("\n\n       LEFT ARROW  : Previous");
        printf("\n       RIGHT ARROW : Next");

        printf("\n\n       P : Play / Pause");
        printf("\n       A : Add Song");
        printf("\n       S : Search Song");
        printf("\n       L : View Playlist");
        printf("\n       Q : Exit Player");

        printf("\n\n       STATUS: %s",
               playing ? "PLAYING" : "PAUSED");

        printf("\n\n========================================");


        // WAIT FOR KEY OR TIMER

        int waited = 0;

        while(waited < 1000 && !_kbhit())
        {
            Sleep(100);
            waited += 100;
        }


        // KEYBOARD INPUT

        if(_kbhit())
        {
            key = _getch();

            // ARROW KEYS
            if(key == 224 || key == 0)
            {
                key = _getch();

                switch(key)
                {
                    case 75:  // LEFT ARROW
                        previous_song(current, &elapsed, &playing);
                        break;

                    case 77:  // RIGHT ARROW
                        next_song(current, &elapsed, &playing);
                        break;
                }
            }

            else
            {
                switch(key)
                {
                    case 'p':
                    case 'P':
                        play_pause(*current, &playing);
                        break;

                    case 'a':
                    case 'A':
                        playing = 0;

                        add_song(head, tail, current);

                        printf("\nPress any key...");
                        getch();
                        break;

                    case 's':
                    case 'S':
                        playing = 0;

                        search_song(*head);

                        printf("\n\nPress any key...");
                        getch();
                        break;

                    case 'l':
                    case 'L':
                        playing = 0;

                        display_playlist_screen(*head, *current);
                        break;

                    case 'q':
                    case 'Q':
                        return;
                }
            }
        }

        // TIMER UPDATE

        else if(playing)
        {
            elapsed++;

            if(elapsed >= duration)
            {
                if((*current)->next != NULL)
                {
                    *current = (*current)->next;
                    elapsed = 0;
                }
                else
                {
                    elapsed = duration;
                    playing = 0;
                }
            }
        }
    }
}


// FREE MEMORY
void free_playlist(song *head)
{
    song *temp;

    while(head != NULL)
    {
        temp = head;
        head = head->next;

        free(temp);
    }
}


// MAIN FUNCTION
int main()
{
    int choice;

    song *head = NULL;
    song *tail = NULL;
    song *current = NULL;

    do
    {
        system("cls");

        printf("\n=================================");
        printf("\n       MUSIC PLAYLIST MANAGER");
        printf("\n=================================");

        printf("\n\n1. Add Song");
        printf("\n2. Display Playlist");
        printf("\n3. Search Song");
        printf("\n4. Music Player");
        printf("\n5. Exit");

        printf("\n\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                add_song(&head, &tail, &current);
                break;

            case 2:
                display_playlist(head);
                break;

            case 3:
                search_song(head);
                break;

            case 4:
                music_player(&head, &tail, &current);
                break;

            case 5:
                printf("\nClosing Music Player...");
                break;

            default:
                printf("\nInvalid choice!");
        }

        if(choice != 5)
        {
            printf("\n\nPress any key to continue...");
            getch();
        }

    }while(choice != 5);

    free_playlist(head);

    return 0;
}
