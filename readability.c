#include <cs50.h>   // for get_string
#include <ctype.h>  // for isalpha and isspace
#include <math.h>   // for round
#include <stdio.h>  // for printf
#include <string.h> // for strlen

int count_letters(string text);
int count_words(string text);
int count_sentences(string text);

int main(void)
{
    string text = get_string("Text: ");

    int letters = count_letters(text);
    int words = count_words(text);
    int sentences = count_sentences(text);

    // L = avg letters per 100 words, S = avg sentences per 100 words
    // cast to float so we don't lose the decimal when dividing
    float L = (float) letters / words * 100;
    float S = (float) sentences / words * 100;

    // coleman-liau formula
    int index = round(0.0588 * L - 0.296 * S - 15.8);

    // print the grade, capping at 16+ on the high end and "Before Grade 1" on the low end
    if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}

int count_letters(string text)
{
    int count = 0;
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        // isalpha returns true for a-z and A-Z, ignores everything else
        if (isalpha(text[i]))
        {
            count++;
        }
    }
    return count;
}

int count_words(string text)
{
    // words = spaces + 1, since input won't start/end with a space
    int count = 1;
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        if (text[i] == ' ')
        {
            count++;
        }
    }
    return count;
}

int count_sentences(string text)
{
    // every . ! or ? marks the end of a sentence
    int count = 0;
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            count++;
        }
    }
    return count;
}
