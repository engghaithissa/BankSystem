#pragma once

#include <iostream>
#include <vector>
using namespace std;

class clsString
{
private:
    string _Value;

public:
    clsString()
    {
        _Value = "";
    }

    clsString(string Value)
    {
        _Value = Value;
    }

    void setValue(string Value)
    {
        _Value = Value;
    }

    string getValue()
    {
        return _Value;
    }

   // __declspec(property(get = getValue, put = setValue)) string Value;

    enum enWhatToCount
    {
        SmallLetters = 0,
        CapitalLetters = 1,
        All = 2
    };

    static short CountWords(string S)
    {
        string delim = " "; // delimiter
        short Counter = 0;
        short pos = 0;
        string sWord; // define a string variable

        // use find() function to get the position of the delimiters
        while ((pos = S.find(delim)) != std::string::npos)
        {
            sWord = S.substr(0, pos); // store the word
            if (sWord != "")
            {
                Counter++;
            }

            // erase() until position and move to next word.
            S.erase(0, pos + delim.length());
        }

        if (S != "")
        {
            Counter++; // it counts the last word of the string.
        }

        return Counter;
    }

    static void PrintFirstLetterOfEachWord(string Sentence)
    {
        cout << "The First Letter of Each Word in the Sentence is : \n";
        cout << Sentence[0] << endl;

        for (short i = 1; i < Sentence.length(); i++)
            if (Sentence[i - 1] == ' ' && Sentence[i] != ' ')
                cout << Sentence[i] << "\n";

        cout << endl;
    }

    static short Length(string S1)
    {
        return S1.length();
    };

    static string UpperFirstLetterOfEachWord(string S1)
    {
        bool isFirstLetter = true;

        for (short i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ' && isFirstLetter)
                S1[i] = toupper(S1[i]);

            isFirstLetter = (S1[i] == ' ' ? true : false);
        }

        return S1;
    }

    static string LowerFirstLetterOfEachWord(string S1)
    {
        bool isFirstLetter = true;

        for (short i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ' && isFirstLetter)
                S1[i] = tolower(S1[i]);

            isFirstLetter = (S1[i] == ' ' ? true : false);
        }

        return S1;
    }

    static string UpperAllString(string S1)
    {
        for (short i = 0; i < S1.length(); i++)
            S1[i] = toupper(S1[i]);

        return S1;
    }

    static string LowerAllString(string S1)
    {
        for (short i = 0; i < S1.length(); i++)
            S1[i] = tolower(S1[i]);

        return S1;
    }

    static char InvertLetterCase(char char1)
    {
        return isupper(char1) ? tolower(char1) : toupper(char1);
    }

    static string InvertAllLettersCase(string S1)
    {
        for (short i = 0; i < S1.length(); i++)
            S1[i] = InvertLetterCase(S1[i]);

        return S1;
    }

    static short CountLetters(string S1, enWhatToCount WhatToCount = enWhatToCount::All)
    {
        if (WhatToCount == enWhatToCount::All)
            return S1.length();

        short Counter = 0;

        for (short i = 0; i < S1.length(); i++)
        {
            if (WhatToCount == enWhatToCount::CapitalLetters && isupper(S1[i]))
                Counter++;

            if (WhatToCount == enWhatToCount::SmallLetters && islower(S1[i]))
                Counter++;
        }

        return Counter;
    }

    static short CountCapitalLetters(string S1)
    {
        short Counter = 0;

        for (short i = 0; i < S1.length(); i++)
            if (isupper(S1[i]))
                Counter++;

        return Counter;
    }

    static short CountSmallLetters(string S1)
    {
        short Counter = 0;

        for (short i = 0; i < S1.length(); i++)
            if (islower(S1[i]))
                Counter++;

        return Counter;
    }

    static short CountSpecificLetter(string S1, char Letter, bool MatchCase = true)
    {
        short Counter = 0;

        for (short i = 0; i < S1.length(); i++)
        {
            if (MatchCase)
            {
                if (S1[i] == Letter)
                    Counter++;
            }
            else
            {
                if (tolower(S1[i]) == tolower(Letter))
                    Counter++;
            }
        }

        return Counter;
    }

    static bool IsVowel(char Ch1)
    {
        Ch1 = tolower(Ch1);

        return ((Ch1 == 'a') || (Ch1 == 'e') || (Ch1 == 'i') || (Ch1 == 'o') || (Ch1 == 'u'));
    }

    static short CountVowels(string S1)
    {
        short Counter = 0;

        for (short i = 0; i < S1.length(); i++)
            if (IsVowel(S1[i]))
                Counter++;

        return Counter;
    }

    static vector<string> Split(string S1, string Delim)
    {
        vector<string> vString;

        short pos = 0;
        string sWord; // define a string variable

        // use find() function to get the position of the delimiters
        while ((pos = S1.find(Delim)) != std::string::npos)
        {
            sWord = S1.substr(0, pos); // store the word
            if (sWord != "")
                vString.push_back(sWord);

            S1.erase(0, pos + Delim.length()); /* erase() until position and move to next word. */
        }

        if (S1 != "")
            vString.push_back(S1); // it adds last word of the string.

        return vString;
    }

    static string TrimLeft(string S1)
    {
        for (short i = 0; i < S1.length(); i++)
            if (S1[i] != ' ')
                return S1.substr(i, S1.length() - i);

        return "";
    }

    static string TrimRight(string S1)
    {
        for (short i = S1.length() - 1; i >= 0; i--)
            if (S1[i] != ' ')
                return S1.substr(0, i + 1);

        return "";
    }

    static string Trim(string S1)
    {
        return (TrimLeft(TrimRight(S1)));
    }

    static string JoinString(vector<string> vString, string Delim)
    {
        string S1 = "";

        for (string &s : vString)
            S1 = S1 + s + Delim;

        return S1.substr(0, S1.length() - Delim.length());
    }

    static string JoinString(string arrString[], short Length, string Delim)
    {
        string S1 = "";

        for (short i = 0; i < Length; i++)
            S1 = S1 + arrString[i] + Delim;

        return S1.substr(0, S1.length() - Delim.length());
    }

    static string ReverseWordsInString(string S1)
    {
        vector<string> vString;
        string S2 = "";

        vString = Split(S1, " ");

        // declare iterator
        vector<string>::iterator iter = vString.end();

        while (iter != vString.begin())
        {
            --iter;

            S2 += *iter + " ";
        }

        S2 = S2.substr(0, S2.length() - 1); // remove last space.

        return S2;
    }

    static string ReplaceWord(string S1, string StringToReplace, string sReplaceTo, bool MatchCase = true)
    {
        vector<string> vString = Split(S1, " ");

        for (string &s : vString)
        {
            if (MatchCase)
            {
                if (s == StringToReplace)
                    s = sReplaceTo;
            }
            else
            {
                if (LowerAllString(s) == LowerAllString(StringToReplace))
                    s = sReplaceTo;
            }
        }

        return JoinString(vString, " ");
    }

    static string RemovePunctuations(string S1)
    {
        string S2 = "";

        for (short i = 0; i < S1.length(); i++)
            if (!ispunct(S1[i]))
                S2 += S1[i];

        return S2;
    }

    //* Function Headers
    short CountWords()
    {
        return CountWords(_Value);
    }

    void PrintFirstLetterOfEachWord()
    {
        PrintFirstLetterOfEachWord(_Value);
    }

    short Length()
    {
        return _Value.length();
    }

    void UpperFirstLetterOfEachWord()
    {
        // no need to return value , this function will directly update the object value
        _Value = UpperFirstLetterOfEachWord(_Value);
    }

    void LowerFirstLetterOfEachWord()
    {
        // no need to return value , this function will directly update the object value
        _Value = LowerFirstLetterOfEachWord(_Value);
    }

    void UpperAllString()
    {
        _Value = UpperAllString(_Value);
    }

    void LowerAllString()
    {
        _Value = LowerAllString(_Value);
    }

    void InvertAllLettersCase()
    {
        _Value = InvertAllLettersCase(_Value);
    }

    short CountCapitalLetters()
    {
        return CountCapitalLetters(_Value);
    }

    short CountSmallLetters()
    {
        return CountSmallLetters(_Value);
    }

    short CountSpecificLetter(char Letter, bool MatchCase = true)
    {
        return CountSpecificLetter(_Value, Letter, MatchCase);
    }

    short CountVowels()
    {
        return CountVowels(_Value);
    }

    vector<string> Split(string Delim)
    {
        return Split(_Value, Delim);
    }

    void TrimLeft()
    {
        _Value = TrimLeft(_Value);
    }

    void TrimRight()
    {
        _Value = TrimRight(_Value);
    }

    void Trim()
    {
        _Value = Trim(_Value);
    }

    void ReverseWordsInString()
    {
        _Value = ReverseWordsInString(_Value);
    }

    string ReplaceWord(string StringToReplace, string sReplaceTo)
    {
        return ReplaceWord(_Value, StringToReplace, sReplaceTo);
    }

    void RemovePunctuations()
    {
        _Value = RemovePunctuations(_Value);
    }
};
