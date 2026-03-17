#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>


/* ---------- helpers ---------- */
void print_card(int card)
{
    if      (card == 11) printf("J ");
    else if (card == 12) printf("Q ");
    else if (card == 13) printf("K ");
    else if (card == 14) printf("A ");
    else                 printf("%d ", card);
}

int string_to_rank(const char *s)
{
    if      (strcmp(s,"J")==0)  return 11;
    else if (strcmp(s,"Q")==0)  return 12;
    else if (strcmp(s,"K")==0)  return 13;
    else if (strcmp(s,"A")==0)  return 14;
    else                        return atoi(s);
}

int valid_rank_string(const char *s)
{
    const char *valid[] = {"2","3","4","5","6","7","8","9","10","J","Q","K","A"};
    int i;
    for (i = 0; i < 13; i++)
        if (strcmp(s, valid[i]) == 0) return 1;
    return 0;
}

/* ---------- shuffle ---------- */
void shuffle(int deck[])
{
    int i, j, temp;
    srand((unsigned)time(0));
    int done[52] = {0};
    for (i = 0; i < 52; i++)
    {
        int count = 0;
        for (j = 0; j < 52; j++)
            if (done[j] == 0) count++;
        if (count == 0) break;

        int num1 = rand() % 52;
        int num2 = rand() % 52;
        while (done[num1] == 1 || done[num2] == 1)
        {
            num1 = rand() % 52;
            num2 = rand() % 52;
        }
        done[num1] = 1; done[num2] = 1;
        temp = deck[num1]; deck[num1] = deck[num2]; deck[num2] = temp;
    }
}

/* ---------- number of players ---------- */
int nplayers()
{
    int n;
    printf("Enter the number of players (2-5): ");
    scanf("%d", &n);
    while (n < 2 || n > 5)
    {
        printf("Please enter a number between 2 and 5: ");
        scanf("%d", &n);
    }
    printf("Number of players: %d\n", n);
    return n;
}

/* ---------- distribute cards ---------- */
void distribute(int n, int deck[], int player_cards[5][52])
{
    int equal_cards = 52 / n;
    int player, i, deckPos = 0;
    for (player = 0; player < n; player++)
    {
        printf("Player %d's hand: ", player + 1);
        for (i = 0; i < equal_cards; i++)
        {
            int card = deck[deckPos++];
            print_card(card);
            player_cards[player][i] = card;
        }
        printf("\n");
    }
}

/* ---------- get expected rank for the round ---------- */
int start(int lead)
{
    char s[5];
    printf("Player %d: Enter the expected rank for this round (2-10, J, Q, K, A): ", lead);
    scanf("%s", s);
    while (!valid_rank_string(s))
    {
        printf("Invalid rank. Enter one of: 2,3,4,5,6,7,8,9,10,J,Q,K,A: ");
        scanf("%s", s);
    }
    return string_to_rank(s);
}

/* ---------- add a card to pile ---------- */
void pile_push(int pile[], int card)
{
    int i;
    for (i = 0; i < 52; i++)
    {
        if (pile[i] == 0)   /* 0 = empty slot */
        {
            pile[i] = card;
            return;
        }
    }
}

/* ---------- count cards in pile ---------- */
int pile_size(int pile[])
{
    int i;
    for (i = 0; i < 52; i++)
        if (pile[i] == 0) return i;
    return 52;
}

/* ---------- count cards in a player's hand ---------- */
int hand_size(int hand[])
{
    int i;
    for (i = 0; i < 52; i++)
        if (hand[i] == 0) return i;
    return 52;
}

/* ---------- challenge / bluff call ----------
   FIX 3: accepts any player 1..n
   FIX 4: pile is cleared after pickup
   Returns the new lead player number (1-based)
   ------------------------------------------- */
int challenge(int current_player, int pile[], int player_cards[][52],
              int *dma_last, int expected, int num, int n)
{
    int challenger, i, lie = 0;

    printf("Which player wants to call bluff? (1-%d): ", n);
    scanf("%d", &challenger);
    while (challenger < 1 || challenger > n)
    {
        printf("Enter a valid player number (1-%d): ", n);
        scanf("%d", &challenger);
    }

    /* check if the played cards actually match the declared rank */
    for (i = 0; i < num; i++)
    {
        if (dma_last[i] != expected)
        {
            lie = 1;
            break;
        }
    }

    int challenged = current_player - 1;   /* 0-based index of person who played */
    int new_lead;

    if (lie == 1)
    {
        /* bluff was real — challenged player picks up pile */
        printf("Bluff caught! Player %d picks up the pile.\n", challenged + 1);
        int hs = hand_size(player_cards[challenged]);
        int ps = pile_size(pile);
        for (i = 0; i < ps; i++)
            player_cards[challenged][hs + i] = pile[i];
        new_lead = challenged + 1;          /* caught bluffer leads next round */
    }
    else
    {
        /* no bluff — challenger was wrong, picks up pile */
        printf("No bluff! Player %d picks up the pile.\n", challenger);
        int hs = hand_size(player_cards[challenger - 1]);
        int ps = pile_size(pile);
        for (i = 0; i < ps; i++)
            player_cards[challenger - 1][hs + i] = pile[i];
        new_lead = challenger;              /* wrong challenger leads next round */
    }

    /* FIX 4: clear pile after pickup */
    memset(pile, 0, sizeof(int) * 52);

    return new_lead;
}

/* ---------- check win condition ----------
   FIX 2: was checking current_player-2, now correctly current_player-1
   ---------------------------------------------------------- */
int game_end(int player_cards[][52], int current_player)
{
    return (player_cards[current_player - 1][0] == 0) ? 1 : 0;
}

/* ---------- return struct from move() ---------- */
struct back
{
    int lead;       /* who plays next (1-based) */
    int end;        /* 1 = game over            */
    int one_done;   /* 1 = round ended, need new expected rank */
    int p_count;    /* pass count carried forward              */
    int expected;   /* FIX 7: carry new expected out when round resets */
};

/* ---------- one player's turn ---------- */
struct back move(int current_player, int player_cards[][52], int pile[],
                 int passed[], int n, int expected, int p_count)
{
    struct back values;
    values.lead     = current_player;
    values.end      = 0;
    values.one_done = 0;
    values.p_count  = p_count;
    values.expected = expected;

    int play, num, i, card, k, flag;
    char cardstring[5];

    while (1)
    {
        printf("\nPlayer %d's turn. Type 0 to pass, 1 to play: ", current_player);
        scanf("%d", &play);
        while (play != 0 && play != 1)
        {
            printf("Invalid. Type 0 to pass, 1 to play: ");
            scanf("%d", &play);
        }

        /* ---- PASS ---- */
        if (play == 0)
        {
            /* check if already passed this round */
            int already_passed = 0;
            for (i = 0; i < 5; i++)
                if (passed[i] == current_player - 1) { already_passed = 1; break; }

            if (!already_passed)
            {
                p_count++;
                for (i = 0; i < 5; i++)
                    if (passed[i] == -1) { passed[i] = current_player - 1; break; }
            }

            printf("Player %d passed.\n", current_player);

            if (p_count == n)
            {
                /* everyone passed — round over, pile discarded */
                printf("All players passed. Round ended. Pile discarded.\n");
                memset(pile,   0, sizeof(int) * 52);
                memset(passed, -1, sizeof(int) * 5);
                p_count = 0;
                values.one_done = 1;
                values.p_count  = 0;
                /* get new expected here and carry it out */
                values.expected = start(current_player);
                values.lead     = current_player;
                return values;
            }

            /* advance to next player */
            current_player = (current_player % n) + 1;
            values.lead    = current_player;
            values.p_count = p_count;
            return values;
        }

        /* ---- PLAY ---- */
        if (play == 1)
        {
            /* player who already passed cannot play this round */
            int already_passed = 0;
            for (i = 0; i < 5; i++)
                if (passed[i] == current_player - 1) { already_passed = 1; break; }

            if (already_passed)
            {
                printf("You already passed this round — turn skipped.\n");
                current_player = (current_player % n) + 1;
                values.lead    = current_player;
                values.p_count = p_count;
                return values;
            }

            /* show hand */
            printf("\nPlayer %d's hand: ", current_player);
            for (i = 0; i < 52; i++)
            {
                if (player_cards[current_player - 1][i] == 0) break;
                print_card(player_cards[current_player - 1][i]);
            }
            printf("\n");

            /* how many cards to play */
            printf("How many cards do you want to play? (1-4): ");
            scanf("%d", &num);
            while (num < 1 || num > 4)
            {
                printf("Enter a number between 1 and 4: ");
                scanf("%d", &num);
            }

            int *dma_last = (int *)calloc(num, sizeof(int));

            for (i = 0; i < num; i++)
            {
                printf("Enter rank of card %d: ", i + 1);
                scanf("%s", cardstring);
                while (!valid_rank_string(cardstring))
                {
                    printf("Invalid rank. Enter one of 2-10,J,Q,K,A: ");
                    scanf("%s", cardstring);
                }
                card = string_to_rank(cardstring);

                /* find & remove card from hand */
                flag = 0;
                for (k = 0; k < 52; k++)
                {
                    if (player_cards[current_player - 1][k] == card)
                    {
                        flag = 1;
                        /* push card onto pile before removing from hand */
                        pile_push(pile, card);

                        /* shift hand left */
                        int x;
                        for (x = k; x < 51; x++)
                            player_cards[current_player - 1][x] =
                                player_cards[current_player - 1][x + 1];
                        player_cards[current_player - 1][51] = 0;

                        dma_last[i] = card;
                        break;
                    }
                }
                if (!flag)
                {
                    printf("You don't have that card. Try again.\n");
                    i--;
                }
            }

            printf("Player %d played %d card(s) as rank ", current_player, num);
            print_card(expected);
            printf("\n");

            /* bluff call? */
            int bluff;
            printf("Does any player want to call bluff? (1=yes, 0=no): ");
            scanf("%d", &bluff);
            while (bluff != 0 && bluff != 1)
            {
                printf("Enter 1 for yes or 0 for no: ");
                scanf("%d", &bluff);
            }

            if (bluff == 1)
            {
                int new_lead = challenge(current_player, pile, player_cards,
                                         dma_last, expected, num, n);
                values.lead     = new_lead;
                values.one_done = 1;
                values.p_count  = 0;
                memset(passed, -1, sizeof(int) * 5);
                /* check win on player who just played */
                values.end = game_end(player_cards, current_player);
            }
            else
            {
                /* no challenge — advance turn */
                int next = (current_player % n) + 1;
                values.lead    = next;
                values.p_count = p_count;
                /* check win on player who just played */
                values.end = game_end(player_cards, current_player);
            }

            free(dma_last);
            return values;
        }
    }
}

/* ---------- main ---------- */
int main()
{
    int pile[52]            = {0};
    int deck[]              = {2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,6,6,6,6,
                                7,7,7,7,8,8,8,8,9,9,9,9,10,10,10,10,
                                11,11,11,11,12,12,12,12,13,13,13,13,14,14,14,14};
    int player_cards[5][52] = {0};
    int passed[5]           = {-1,-1,-1,-1,-1};
    int i, lead, n;

    shuffle(deck);
    n = nplayers();
    distribute(n, deck, player_cards);

    printf("Which player will be the lead? (1-%d): ", n);
    scanf("%d", &lead);
    while (lead < 1 || lead > n)
    {
        printf("Enter a valid player number (1-%d): ", n);
        scanf("%d", &lead);
    }

    int expected = start(lead);

    struct back round;
    round.p_count  = 0;
    round.one_done = 0;
    round.end      = 0;
    round.lead     = lead;
    round.expected = expected;

    while (1)
    {
        round = move(round.lead, player_cards, pile, passed, n,
                     round.expected, round.p_count);

        /* win check and message */
        if (round.end == 1)
        {
            /* find who has empty hand */
            int winner = -1;
            for (i = 0; i < n; i++)
                if (player_cards[i][0] == 0) { winner = i + 1; break; }
            printf("\nGame over! Player %d wins!\n", winner);
            break;
        }

        /* if round ended (all passed or bluff called), get new expected */
        if (round.one_done == 1)
        {
            /* expected already set inside move() for all-pass case;
               for bluff case we ask the new lead for it */
            if (round.expected == expected)   
                round.expected = start(round.lead);
            expected       = round.expected;
            round.one_done = 0;
            printf("--- New round. Lead: Player %d, Expected rank: ", round.lead);
            print_card(expected);
            printf("---\n");
        }
    }

    return 0;
}