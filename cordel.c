#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define MAX_POSSIBLE_ATTEMPTS 1000
#define ATTEMPTS_NUM 6
#define WORDS_LEN 200
char *words[] = {
    "apple",
    "about",
    "after",
    "again",
    "below",
    "bring",
    "brain",
    "brave",
    "chair",
    "chant",
    "crate",
    "crane",
    "creek",
    "dream",
    "drink",
    "drive",
    "earth",
    "eagle",
    "elder",
    "event",
    "every",
    "field",
    "final",
    "first",
    "flame",
    "floor",
    "fruit",
    "ghost",
    "giant",
    "grand",
    "grape",
    "green",
    "group",
    "habit",
    "happy",
    "heart",
    "heavy",
    "honor",
    "hotel",
    "house",
    "human",
    "image",
    "index",
    "inner",
    "input",
    "islet",
    "joint",
    "judge",
    "known",
    "label",
    "large",
    "laugh",
    "layer",
    "learn",
    "light",
    "limit",
    "local",
    "lower",
    "magic",
    "major",
    "maple",
    "march",
    "match",
    "metal",
    "minor",
    "model",
    "money",
    "month",
    "mount",
    "music",
    "naval",
    "never",
    "noise",
    "north",
    "novel",
    "ocean",
    "offer",
    "order",
    "outer",
    "paint",
    "panel",
    "party",
    "peace",
    "piece",
    "place",
    "plane",
    "plant",
    "point",
    "power",
    "press",
    "pride",
    "prize",
    "prime",
    "print",
    "probe",
    "proud",
    "queen",
    "quick",
    "quiet",
    "radio",
    "raise",
    "rapid",
    "reach",
    "ready",
    "relax",
    "river",
    "rough",
    "round",
    "royal",
    "scale",
    "scene",
    "scope",
    "score",
    "sense",
    "serve",
    "seven",
    "sharp",
    "sheep",
    "sheet",
    "shelf",
    "shift",
    "shirt",
    "shock",
    "shoot",
    "short",
    "shown",
    "sight",
    "since",
    "sixth",
    "skill",
    "skull",
    "sleep",
    "slice",
    "slide",
    "small",
    "smart",
    "smoke",
    "solid",
    "solve",
    "sorry",
    "sound",
    "south",
    "space",
    "spare",
    "speed",
    "spend",
    "split",
    "spoil",
    "sport",
    "stamp",
    "stand",
    "start",
    "state",
    "steam",
    "steel",
    "steep",
    "stick",
    "still",
    "stock",
    "stone",
    "story",
    "stove",
    "storm",
    "store",
    "strip",
    "stunt",
    "study",
    "sugar",
    "super",
    "sweet",
    "table",
    "taste",
    "teach",
    "thank",
    "theme",
    "thick",
    "thing",
    "think",
    "third",
    "those",
    "throw",
    "thumb",
    "tight",
    "tiger",
    "title",
    "today",
    "token",
    "topic",
    "total",
    "touch",
    "tough",
    "tower",
    "trace",
    "track",
    "trade",
    "train",
    "treat",
    "trend",
    "trial",
    "trust"};

typedef enum
{
    NOT_CONTAINED,
    WRONG_INDEX,
    CORRECT_INDEX
} character_state;

typedef struct
{
    char *word;
    character_state state[5];
} attempt;

attempt attempts[MAX_POSSIBLE_ATTEMPTS];
char excluded_characters[26];
unsigned int attempts_used = 0;
char *word;

void get_attempt()
{
    char input[6];
    bool guess_valid = false;

    while (!guess_valid)
    {
        printf("Take a guess: ");
        scanf("%5s", input);

        if (strlen(input) != 5)
        {
            printf("Word needs to be 5 characters long\n");
            fflush(stdout);
        }
        else
        {
            bool found_word = false;
            for (unsigned int i = 0; i < WORDS_LEN; i++)
            {
                found_word = strcmp(words[i], input) == 0 ? true : found_word;
            }

            if (!found_word)
            {
                printf("Word not in the words list\n");
                fflush(stdout);
            }
            else
            {
                bool not_yet_guessed = true;
                for (unsigned int i = 0; i < attempts_used; i++)
                {
                    not_yet_guessed = strcmp(attempts[i].word, input) == 0 ? false : not_yet_guessed;
                }

                if (not_yet_guessed)
                {
                    if (attempts_used >= MAX_POSSIBLE_ATTEMPTS)
                    {
                        printf("Took the maximum possible amount of tries\n");
                        fflush(stdout);
                    }
                    else
                    {
                        for (int i = 0; i < 5; i++)
                        {
                            if (word[i] == input[i])
                            {
                                attempts[attempts_used].state[i] = CORRECT_INDEX;
                            }
                            else
                            {
                                bool contains_char = false;
                                for (int j = 0; j < 5; j++)
                                {
                                    if (word[j] == input[i])
                                    {
                                        attempts[attempts_used].state[i] = WRONG_INDEX;
                                        contains_char = true;
                                    }
                                }

                                if (!contains_char)
                                {
                                    attempts[attempts_used].state[i] = NOT_CONTAINED;
                                    contains_char = false;

                                    for (int j = 0; j < 26; j++)
                                    {
                                        if (excluded_characters[j] == input[i])
                                        {
                                            contains_char = true;
                                            break;
                                        }
                                    }

                                    if (!contains_char)
                                    {
                                        for (int j = 0; j < 26; j++)
                                        {
                                            if (excluded_characters[j] == 0)
                                            {
                                                excluded_characters[j] = input[i];
                                                break;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        attempts[attempts_used].word = strdup(input);
                        attempts_used++;
                        guess_valid = true;
                    }
                }
                else
                {
                    printf("Already guessed this word\n");
                    fflush(stdout);
                }
            }
        }
    }
}

void print_game()
{
    printf("\x1b[2J\x1b[H");
    printf("--- CORDEL ---\n\n");
    for (unsigned int i = 0; i < attempts_used; i++)
    {
        for (unsigned int j = 0; j < 5; j++)
        {
            switch (attempts[i].state[j])
            {
            case NOT_CONTAINED:
                printf("\x1b[97m%c\x1b[0m ", attempts[i].word[j]);
                break;
            case WRONG_INDEX:
                printf("\x1b[93m%c\x1b[0m ", attempts[i].word[j]);
                break;
            case CORRECT_INDEX:
                printf("\x1b[92m%c\x1b[0m ", attempts[i].word[j]);
                break;
            }
        }

        printf("\n");
    }

    printf("Excluded characters: ");
    for (int i = 0; i < 26; i++)
    {
        printf("%c", excluded_characters[i]);

        if (i != 25 && excluded_characters[i] != 0 && excluded_characters[i + 1] != 0)
        {
            printf(", ");
        }
    }

    printf("\n\n");
}

int main()
{
    srand(time(NULL));
    word = words[rand() % WORDS_LEN];
    bool win_condition = false;
    
    while (attempts_used < ATTEMPTS_NUM)
    {
        get_attempt();
        print_game();

        win_condition = true;
        for (int i = 0; i < 5; i++)
        {
            win_condition = attempts[attempts_used - 1].state[1] != CORRECT_INDEX ? false : win_condition;
        }

        if (win_condition)
        {
            printf("You guessed it!\n");
        }
    }

    if (!win_condition) {
        printf("You ran out of attempts!\n");
    }

    return 0;
}