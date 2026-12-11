///KITCHEN CORNER : SIZZLE & SERVE

#include <stdio.h>
#include <stdlib.h>    //dynamic memory allocation,rand(),free()
#include <string.h>
#include <time.h>
#include <windows.h>

#define RESET  "\033[0m"  //font reset to default
#define BOLD "\033[1m"
#define RED    "\033[31m"
#define GREEN  "\033[32m"
#define YELLOW "\033[33m"
#define CYAN   "\033[36m"
#define BLUE   "\033[34m"

#define CLEAR_SCREEN "\033[2J\033[H" //clear terminal screen
#define LINE   "\033[2m --------------------------------------------\033[0m\n"
#define HINT_TEXT  "⚠️ type " CYAN "hint" RESET " for help"
#define TOTAL_DISHES 4
#define TOTAL_INGREDIENTS 6
#define INGREDIENTS_PER_DISH 3
#define INITIAL_ORDERS 3
#define MAX_HEARTS 3
#define GOAL 10       /* orders to finish to win the shift */


typedef struct Order {
    int dish;
    int vip;
    struct Order *next;
} ORDER;

ORDER *head = NULL;
ORDER *tail = NULL;

int ordersAdded = 0;

char *ingredientName[TOTAL_INGREDIENTS] = {"Egg", "Cheese", "Bread", "Rice", "Chicken", "Onion"};
char *ingredientIcon[TOTAL_INGREDIENTS] = {"🥚",  "🧀",     "🍞",   "🍚",   "🍗",     "🧅"};

char *dishName[TOTAL_DISHES] = {"Omelette", "Fried Rice","Sandwich","Chicken Salad"};
char *dishIcon[TOTAL_DISHES] = {"🍳", "🍛","🥪","🥗"};

int recipe[TOTAL_DISHES][INGREDIENTS_PER_DISH] = {
    {0, 1, 5},     // Omelette    = Egg  + Cheese + onion
    {3, 4, 5},      // Fried Rice = Rice + Chicken + Onion
    {2, 1, 4},      // Sandwich = bread + chese + Chicken
    {1, 4, 5}       //Chicken Salad = Chese+ Chicken+ onion
};

int isQueueEmpty()
{
    return head==NULL;
}

void insertBegin(ORDER *n)
{
    if (isQueueEmpty())
    {
        head = n;
        tail = n;
        n->next = NULL;
    }
    else{
        n->next = head;
        head = n;
    }
}
void insertEnd(ORDER *n)
{
    n->next = NULL;
    if (isQueueEmpty())
    {
        head = n;
        tail = n;
    }
    else{
        tail->next = n;
        tail = n;
    }
}
void NewOrder()
{
    ORDER *n = malloc(sizeof(ORDER));
    if (n==NULL)
    {
        return;
    }
    n->dish = rand() % TOTAL_DISHES;
    n->vip = (rand() % 4 == 0);

    if (n->vip == 1)
    {
        insertBegin(n);
    }
    else
    {
        insertEnd(n);
    }
    ordersAdded++;
}

void DeleteBegin()   /* serve */
{
    if (isQueueEmpty())
    {
        return;
    }
    ORDER *old = head;
    head = head->next;

    if (isQueueEmpty())
    {
        tail = NULL;
    }
    free(old);
}
void Display(int hearts, int score, char *msg)
{
    printf(CLEAR_SCREEN);
    printf(LINE);

    //heart count
    printf("   Hearts | ");
    for (int i = 0; i < MAX_HEARTS; i++)
    {
        printf(i < hearts ? "💖  " : "🖤 ");          /* lost heart = black heart */
    }
    printf("|");
    //score count
    printf("      Score|⭐ %d |\n", score);
    printf(LINE);

    //order sequence
    printf("\n" CYAN " ORDERS : " RESET);
    for (ORDER *p = head; p != NULL; p = p->next)
    {
        if (p == head)
        {
            printf("-> ");
        }
        printf(" %s%s  ", dishIcon[p->dish], p->vip ? "👑" : "");
    }
    printf("\n\n");
    printf(LINE);

    printf("  %s\n", msg);
    printf(LINE);


    //display ingredient
    printf("  ");
    for (int i = 0; i < TOTAL_INGREDIENTS; i++)
    {
        printf("[%d]%s ", i + 1, ingredientIcon[i]);
    }
    printf("[0]❌\n");
    printf(LINE);

    printf("  > ");
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    char userinput[50];
    char msg[150] = HINT_TEXT;
    int hearts = MAX_HEARTS;
    int score = 0;

    srand((unsigned)time(NULL));

    printf(CLEAR_SCREEN);
    printf("\n" YELLOW BOLD "🍳 KITCHEN CORNER : SIZZLE & SERVE ♨️ " RESET "\n\n");
    printf(RED" RULES :\n"RESET);
    printf(" 1. Wrong ingredients = lose a heart.\n");
    printf(" 2. 👑 VIP = double points!\n");
    printf(" 3. Finish %d orders to win!\n\n", GOAL);
    printf(CYAN " RECIPES :" RESET "\n");
    //display recipes
    for (int i= 0; i < TOTAL_DISHES; i++)
    {
        printf(" %d. %s %s = ",i+1, dishIcon[i], dishName[i]);
        for (int j = 0; j < INGREDIENTS_PER_DISH; j++)
        {
            printf("%s %s  ", ingredientIcon[recipe[i][j]],
                              ingredientName[recipe[i][j]]);
        }
        printf("\n");
    }

    printf(GREEN BOLD"\n Enter to start..."RESET);
    getchar();

    //3 random orders
    for (int i = 0; i < INITIAL_ORDERS; i++)
    {
        NewOrder();
    }
    //gameloop
    while (!isQueueEmpty() && hearts > 0)
    {
        Display(hearts, score, msg);
        if (fgets(userinput, sizeof userinput, stdin) == NULL)
        {
            break;
        }
        if (userinput[0] == '0') //[0]-> Exit
        {
            break;
        }
        if (strncmp(userinput, "hint", 4) == 0) //matches first four charecter
        {
            if (score < 100)
            {
                snprintf(msg, sizeof(msg), GREEN "Need at least 100 ⭐ for a hint!" RESET);
            }
            else{
                int penalty = (score * 20) / 100;
                score -= penalty;

                snprintf(msg, sizeof(msg), "💡 ");
                for (int i = 0; i < INGREDIENTS_PER_DISH; i++)
                {
                    strcat(msg, ingredientIcon[recipe[head->dish][i]]);
                    strcat(msg, " ");
                }
                char costText[40];
                snprintf(costText, sizeof(costText), RED "(-%d ⭐)" RESET, penalty);
                strcat(msg, costText);
            }
            continue;  //goes to while loop again
        }
        /* mark every ingredient number (1-6) the player typed */
        int picked[TOTAL_INGREDIENTS] = {0};
        int count = 0;

        for (int i = 0; userinput[i] != '\0'; i++){
             if (userinput[i] >= '1' && userinput[i] <= '6')
            {
                picked[userinput[i]-'1']=1;
                count++;
            }
        }
        if (count != INGREDIENTS_PER_DISH)
        {
            strcpy(msg, YELLOW "Pick 3 different ingredients" RESET);
            continue;
        }
        int matched = 0;
        for (int i = 0; i < INGREDIENTS_PER_DISH; i++) //checks 3 ingredients
        {
            if (picked[recipe[head->dish][i]])   ///recipe[TOTAL_DISHES][INGREDIENTS_PER_DISH]
            {
                matched++;
            }
        }
        if (matched == INGREDIENTS_PER_DISH)
        {
            int points = head->vip ? 90 : 50; //score value
            score += points;
            strcpy(msg, GREEN "✅ Served!" RESET);

            DeleteBegin();

            if (ordersAdded < GOAL){
                NewOrder();
            }
        }
        else{
            hearts--;
            strcpy(msg, RED "❌ Wrong ingredients!" RESET);
        }
    }

    //exit screen
    printf(CLEAR_SCREEN);
    printf( CYAN BOLD"   🍳 KITCHEN CORNER.... " RESET);
    printf("\n" YELLOW "  ....SIZZLE & SERVE ♨️ " RESET "\n\n");

    if (head == NULL){
        printf(GREEN " 🏆 SHIFT COMPLETE!" RESET "\n");
    }
    else if (hearts == 0){
        printf(RED " 💔 GAME OVER" RESET "\n");
    }
    else{
        printf(" 🪄 TRY Again?!\n");
    }
    printf(" ⭐ Score:" RED BOLD " %d\n" RESET, score);
    printf("\n Developed by:"GREEN" Fatema Islam Maisha 🎀\n\n"RESET);


    while (head != NULL){
        DeleteBegin();
    }

    return 0;
}
