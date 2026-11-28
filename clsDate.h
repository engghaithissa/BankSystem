#pragma once
#pragma warning(disable : 4996) // disable time error

#include <iostream>
#include <string>
#include "clsString.h"
using namespace std;

class clsDate
{
private:
    short _Day = 1;
    short _Month = 1;
    short _Year = 1980;

public:
    clsDate()
    {
        time_t t = time(0);
        tm *now = localtime(&t);
        _Day = now->tm_mday;
        _Month = now->tm_mon + 1;
        _Year = now->tm_year + 1900;
    }

    clsDate(string sDate)
    {
        vector<string> vDate;
        vDate = clsString::Split(sDate, "/");

        _Day = stoi(vDate[0]);
        _Month = stoi(vDate[1]);
        _Year = stoi(vDate[2]);
    }

    clsDate(short Day, short Month, short Year)
    {
        _Day = Day;
        _Month = Month;
        _Year = Year;
    }

    clsDate(short DateOrderInYear, short Year)
    {
        clsDate Date1 = GetDateFromDayOrderInYear(DateOrderInYear, Year);

        _Day = Date1._Day;
        _Month = Date1._Month;
        _Year = Date1._Year;
    }

    void setDay(short Day)
    {
        _Day = Day;
    }

    short getDay()
    {
        return _Day;
    }

    // __declspec(property(get = getDay, put = setDay)) short Day;

    void setMonth(short Month)
    {
        _Month = Month;
    }

    short getMonth()
    {
        return _Month;
    }

    // __declspec(property(get = getMonth, put = setMonth)) short Month;

    void setYear(short Year)
    {
        _Year = Year;
    }

    short getYear()
    {
        return _Year;
    }

    // __declspec(property(get = getYear, put = setYear)) short Year;

    void Print()
    {
        cout << DateToString() << endl;
    }

    static clsDate GetSystemDate()
    {
        time_t t = time(0);
        tm *now = localtime(&t);

        short Day, Month, Year;

        Day = now->tm_mday;
        Month = now->tm_mon + 1;
        Year = now->tm_year + 1900;

        return clsDate(Day, Month, Year);
    }

    static bool IsValidDate(clsDate Date)
    {
        if (Date.getDay() < 1 || Date.getDay() > 31)
            return false;

        if (Date.getMonth() < 1 || Date.getMonth() > 12)
            return false;

        if (Date.getMonth() == 2)
        {
            if (IsLeapYear(Date.getYear()))
            {
                if (Date.getDay() > 29)
                    return false;
            }
            else if (Date.getDay() > 28)
                return false;
        }

        short DayInMonth = NumberOfDaysInAMonth(Date.getMonth(), Date.getYear());

        if (Date.getDay() > DayInMonth)
            return false;

        return true;
    }

    static string DateToString(clsDate Date)
    {
        return to_string(Date._Day) + " / " + to_string(Date._Month) + " / " + to_string(Date._Year);
    }

    static bool IsLeapYear(short Year)
    {
        return ((Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0));
    }

    static short NumberOfDaysInAYear(short Year)
    {
        return IsLeapYear(Year) ? 366 : 365;
    }

    static short NumberOfHoursInAYear(short Year)
    {
        return NumberOfDaysInAYear(Year) * 24;
    }

    static int NumberOfMinutesInAYear(short Year)
    {
        return NumberOfHoursInAYear(Year) * 60;
    }

    static int NumberOfSecondsInAYear(short Year)
    {
        return NumberOfMinutesInAYear(Year) * 60;
    }

    static short NumberOfDaysInAMonth(short Month, short Year)
    {
        if (Month < 1 || Month > 12)
            return 0;

        int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

        return (Month == 2) ? (IsLeapYear(Year) ? 29 : 28) : days[Month - 1];
    }

    static short NumberOfHoursInAMonth(short Month, short Year)
    {
        return NumberOfDaysInAMonth(Month, Year) * 24;
    }

    static int NumberOfMinutesInAMonth(short Month, short Year)
    {
        return NumberOfHoursInAMonth(Month, Year) * 60;
    }

    static int NumberOfSecondsInAMonth(short Month, short Year)
    {
        return NumberOfMinutesInAMonth(Month, Year) * 60;
    }

    static short DayOfWeekOrder(short Day, short Month, short Year)
    {
        short d, y, m;
        d = (14 - Month) / 12;
        y = Year - d;
        m = Month + (12 * d) - 2;
        // Gregorian:
        // 0:sun, 1:Mon, 2:Tue...etc

        return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
    }

    static string DayShortName(short DayOfWeekOrder)
    {
        string arrDayNames[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

        return arrDayNames[DayOfWeekOrder];
    }

    static string DayShortName(short Day, short Month, short Year)
    {
        string arrDayNames[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

        return arrDayNames[DayOfWeekOrder(Day, Month, Year)];
    }

    static string MonthShortName(short MonthNumber)
    {
        string Months[12] = {"Jan", "Feb", "Mar",
                             "Apr", "May", "Jun",
                             "Jul", "Aug", "Sep",
                             "Oct", "Nov", "Dec"};

        return (Months[MonthNumber - 1]);
    }

    static void PrintMonthCalendar(short Month, short Year)
    {
        int NumberOfDays;
        // Index of the day from 0 to 6
        int current = DayOfWeekOrder(1, Month, Year);
        NumberOfDays = NumberOfDaysInAMonth(Month, Year);

        // Print the current month name
        printf("\n _______________%s_______________\n\n",
               MonthShortName(Month).c_str());

        // Print the columns
        printf(" Sun Mon Tue Wed Thu Fri Sat\n");

        // Print appropriate spaces
        int i;
        for (i = 0; i < current; i++)
            printf(" ");

        for (int j = 1; j <= NumberOfDays; j++)
        {
            printf("%5d", j);
            if (++i == 7)
            {
                i = 0;
                printf("\n");
            }
        }

        printf("\n _________________________________\n");
    }

    static void PrintYearCalendar(int Year)
    {
        printf("\n _________________________________\n\n");
        printf(" Calendar - %d\n", Year);
        printf(" _________________________________\n");

        for (int i = 1; i <= 12; i++)
            PrintMonthCalendar(i, Year);

        return;
    }

    static short DaysFromTheBeginingOfTheYear(short Day, short Month, short Year)
    {
        short TotalDays = 0;
        for (int i = 1; i <= Month - 1; i++)
            TotalDays += NumberOfDaysInAMonth(i, Year);

        TotalDays += Day;

        return TotalDays;
    }

    static clsDate GetDateFromDayOrderInYear(short DateOrderInYear, short Year)
    {
        clsDate Date;

        short RemainingDays = DateOrderInYear;
        short MonthDays = 0;
        Date.setYear(Year);
        Date.setMonth(1);

        while (true)
        {
            MonthDays = NumberOfDaysInAMonth(Date.getMonth(), Year);

            if (RemainingDays > MonthDays)
            {
                RemainingDays -= MonthDays;
                Date.setMonth(Date.getMonth() + 1);
            }
            else
            {
                Date.setDay(RemainingDays);
                break;
            }
        }

        return Date;
    }

    void AddDays(short Days)
    {
        short RemainingDays = Days + DaysFromTheBeginingOfTheYear(_Day, _Month, _Year);
        short MonthDays = 0;
        _Month = 1;

        while (true)
        {
            MonthDays = NumberOfDaysInAMonth(_Month, _Year);

            if (RemainingDays > MonthDays)
            {
                RemainingDays -= MonthDays;
                _Month++;

                if (_Month > 12)
                {
                    _Month = 1;
                    _Year++;
                }
            }
            else
            {
                _Day = RemainingDays;
                break;
            }
        }
    }

    static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
    {
        return (Date1.getYear() < Date2.getYear()) ? true : ((Date1.getYear() == Date2.getYear()) ? (Date1.getMonth() < Date2.getMonth() ? true : (Date1.getMonth() == Date2.getMonth() ? Date1.getDay() < Date2.getDay() : false)) : false);
    }

    static bool IsDate1EqualDate2(clsDate Date1, clsDate Date2)
    {
        return (Date1.getYear() == Date2.getYear()) ? ((Date1.getMonth() == Date2.getMonth()) ? ((Date1.getDay() == Date2.getDay()) ? true : false) : false) : false;
    }

    static bool IsLastDayInMonth(clsDate Date)
    {
        return (Date.getDay() == NumberOfDaysInAMonth(Date.getMonth(), Date.getYear()));
    }

    static bool IsLastMonthInYear(short Month)
    {
        return (Month == 12);
    }

    static clsDate AddOneDay(clsDate Date)
    {
        if (IsLastDayInMonth(Date))
        {
            if (IsLastMonthInYear(Date.getMonth()))
            {
                Date.setMonth(Date.getMonth() + 1);
                Date.setDay(Date.getDay() + 1);
                Date.setYear(Date.getYear() + 1);
            }
            else
            {
                Date.setMonth(Date.getMonth() + 1);
                Date.setDay(Date.getDay() + 1);
            }
        }
        else
        {
            Date.setDay(Date.getDay() + 1);
        }

        return Date;
    }

    static void SwapDates(clsDate &Date1, clsDate &Date2)
    {
        clsDate TempDate;

        TempDate = Date1;
        Date1 = Date2;
        Date2 = TempDate;
    }

    static int GetDifferenceInDays(clsDate Date1, clsDate Date2, bool IncludeEndDay = false)
    {
        // this will take care of negative diff
        int Days = 0;
        short SwapFlagValue = 1;

        if (!IsDate1BeforeDate2(Date1, Date2))
        {
            // Swap Dates
            SwapDates(Date1, Date2);
            SwapFlagValue = -1;
        }

        while (IsDate1BeforeDate2(Date1, Date2))
        {
            Days++;
            Date1 = AddOneDay(Date1);
        }

        return IncludeEndDay ? ++Days * SwapFlagValue : Days * SwapFlagValue;
    }

    static short CalculateMyAgeInDays(clsDate DateOfBirth)
    {
        return GetDifferenceInDays(DateOfBirth, clsDate::GetSystemDate(), true);
        // above no need to have nonstatic function for the object
        // because it does not depend on any data from it.
    }

    static clsDate IncreaseDateByOneWeek(clsDate &Date)
    {
        for (int i = 1; i <= 7; i++)
            Date = AddOneDay(Date);

        return Date;
    }

    clsDate IncreaseDateByXWeeks(short Weeks, clsDate &Date)
    {
        for (short i = 1; i <= Weeks; i++)
            Date = IncreaseDateByOneWeek(Date);

        return Date;
    }

    clsDate IncreaseDateByOneMonth(clsDate &Date)
    {
        if (Date.getMonth() == 12)
        {
            Date.setMonth(Date.getMonth() + 1);
            Date.setYear(Date.getYear() + 1);
        }
        else
            Date.setMonth(Date.getMonth() + 1);

        // last check day in date should not exceed max days in the current month
        // example if date is 31/1/2022 increasing one month should not be 31 / 2 / 2022,
        // it should be 28/2/2022

        short NumberOfDaysInCurrentMonth = NumberOfDaysInAMonth(Date.getMonth(), Date.getYear());

        if (Date.getDay() > NumberOfDaysInCurrentMonth)
            Date.setDay(NumberOfDaysInCurrentMonth);

        return Date;
    }

    clsDate IncreaseDateByXDays(short Days, clsDate &Date)
    {
        for (short i = 1; i <= Days; i++)
            Date = AddOneDay(Date);

        return Date;
    }

    clsDate IncreaseDateByXMonths(short Months, clsDate &Date)
    {
        for (short i = 1; i <= Months; i++)
            Date = IncreaseDateByOneMonth(Date);

        return Date;
    }

    static clsDate IncreaseDateByOneYear(clsDate &Date)
    {
        Date.setYear(Date.getYear() + 1);

        return Date;
    }

    clsDate IncreaseDateByXYears(short Years, clsDate &Date)
    {
        Date.setYear(Date.getYear() + Years);

        return Date;
    }

    clsDate IncreaseDateByOneDecade(clsDate &Date)
    {
        // Period of 10 years
        Date.setYear(Date.getYear() + 10);

        return Date;
    }

    clsDate IncreaseDateByXDecades(short Decade, clsDate &Date)
    {
        Date.setYear(Date.getYear() + (Decade * 10));

        return Date;
    }

    clsDate IncreaseDateByOneCentury(clsDate &Date)
    {
        // Period of 100 years
        Date.setYear(Date.getYear() + 100);

        return Date;
    }

    clsDate IncreaseDateByOneMillennium(clsDate &Date)
    {
        // Period of 1000 years
        Date.setYear(Date.getYear() + 1000);

        return Date;
    }

    static clsDate DecreaseDateByOneDay(clsDate Date)
    {
        if (Date.getDay() == 1)
        {
            if (Date.getMonth() == 1)
            {
                Date.setDay(31);
                Date.setMonth(12);
                Date.setYear(Date.getYear() - 1);
            }
            else
            {
                Date.setMonth(Date.getMonth() - 1);
                Date.setDay(NumberOfDaysInAMonth(Date.getMonth(), Date.getYear()));
            }
        }
        else
            Date.setDay(Date.getDay() - 1);

        return Date;
    }

    static clsDate DecreaseDateByOneWeek(clsDate &Date)
    {
        for (int i = 1; i <= 7; i++)
            Date = DecreaseDateByOneDay(Date);

        return Date;
    }

    static clsDate DecreaseDateByXWeeks(short Weeks, clsDate &Date)
    {
        for (short i = 1; i <= Weeks; i++)
            Date = DecreaseDateByOneWeek(Date);

        return Date;
    }

    static clsDate DecreaseDateByOneMonth(clsDate &Date)
    {
        if (Date.getMonth() == 1)
        {
            Date.setMonth(12);
            Date.setYear(Date.getYear() - 1);
        }
        else
            Date.setMonth(Date.getMonth() - 1);

        // last check day in date should not exceed max days in the current month
        // example if date is 31/3/2022 decreasing one month should not be 31 / 2 / 2022,
        //   it should be 28/2/2022

        short NumberOfDaysInCurrentMonth = NumberOfDaysInAMonth(Date.getMonth(), Date.getYear());

        if (Date.getDay() > NumberOfDaysInCurrentMonth)
            Date.setDay(NumberOfDaysInCurrentMonth);

        return Date;
    }

    static clsDate DecreaseDateByXDays(short Days, clsDate &Date)
    {
        for (short i = 1; i <= Days; i++)
            Date = DecreaseDateByOneDay(Date);

        return Date;
    }

    static clsDate DecreaseDateByXMonths(short Months, clsDate &Date)
    {
        for (short i = 1; i <= Months; i++)
            Date = DecreaseDateByOneMonth(Date);

        return Date;
    }

    static clsDate DecreaseDateByOneYear(clsDate &Date)
    {
        Date.setYear(Date.getYear() - 1);

        return Date;
    }

    static clsDate DecreaseDateByXYears(short Years, clsDate &Date)
    {
        Date.setYear(Date.getYear() - Years);

        return Date;
    }

    static clsDate DecreaseDateByOneDecade(clsDate &Date)
    {
        // Period of 10 years
        Date.setYear(Date.getYear() - 10);

        return Date;
    }

    static clsDate DecreaseDateByXDecades(short Decades, clsDate &Date)
    {
        Date.setYear(Date.getYear() - (Decades * 10));
        return Date;
    }

    static clsDate DecreaseDateByOneCentury(clsDate &Date)
    {
        // Period of 100 years
        Date.setYear(Date.getYear() - 100);
        return Date;
    }

    static clsDate DecreaseDateByOneMillennium(clsDate &Date)
    {
        // Period of 1000 years
        Date.setYear(Date.getYear() - 1000);
        return Date;
    }

    static short IsEndOfWeek(clsDate Date)
    {
        return DayOfWeekOrder(Date.getDay(), Date.getMonth(), Date.getYear()) == 6;
    }

    static bool IsWeekEnd(clsDate Date)
    {
        // Weekends are Fri and Sat
        short DayIndex = DayOfWeekOrder(Date.getDay(), Date.getMonth(), Date.getYear());

        return (DayIndex == 5 || DayIndex == 6);
    }

    static bool IsBusinessDay(clsDate Date)
    {
        return !IsWeekEnd(Date);
    }

    static short DaysUntilTheEndOfWeek(clsDate Date)
    {
        return 6 - DayOfWeekOrder(Date.getDay(), Date.getMonth(), Date.getYear());
    }

    static short DaysUntilTheEndOfMonth(clsDate Date1)
    {
        clsDate EndOfMonthDate;

        EndOfMonthDate.setDay(NumberOfDaysInAMonth(Date1.getMonth(), Date1.getYear()));
        EndOfMonthDate.setMonth(Date1.getMonth());
        EndOfMonthDate.setYear(Date1.getYear());

        return GetDifferenceInDays(Date1, EndOfMonthDate, true);
    }

    static short DaysUntilTheEndOfYear(clsDate Date1)
    {
        clsDate EndOfYearDate;

        EndOfYearDate.setDay(31);
        EndOfYearDate.setMonth(12);
        EndOfYearDate.setYear(Date1.getYear());

        return GetDifferenceInDays(Date1, EndOfYearDate, true);
    }

    static short CalculateBusinessDays(clsDate DateFrom, clsDate DateTo)
    {
        short Days = 0;

        while (IsDate1BeforeDate2(DateFrom, DateTo))
        {
            if (IsBusinessDay(DateFrom))
                Days++;

            DateFrom = AddOneDay(DateFrom);
        }

        return Days;
    }

    static short CalculateVacationDays(clsDate DateFrom, clsDate DateTo)
    {
        return GetDifferenceInDays(DateFrom, DateTo) - CalculateBusinessDays(DateFrom, DateTo);
    }

    static clsDate CalculateVacationReturnDate(clsDate DateFrom, short VacationDays)
    {
        short WeekEndCounter = 0;

        for (short i = 1; i <= VacationDays; i++)
        {
            if (IsWeekEnd(DateFrom))
                WeekEndCounter++;

            DateFrom = AddOneDay(DateFrom);
        }
        // to add weekends
        for (short i = 1; i <= WeekEndCounter; i++)
            DateFrom = AddOneDay(DateFrom);

        return DateFrom;
    }

    static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
    {
        return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
    }

    enum enDateCompare
    {
        Before = -1,
        Equal = 0,
        After = 1
    };

    static enDateCompare CompareDates(clsDate Date1, clsDate Date2)
    {
        if (IsDate1BeforeDate2(Date1, Date2))
            return enDateCompare::Before;

        if (IsDate1EqualDate2(Date1, Date2))
            return enDateCompare::Equal;

        // this is faster
        return enDateCompare::After;
    }

    //* Function Headers
    bool IsValid()
    {
        return IsValidDate(*this);
    }

    string DateToString()
    {
        return DateToString(*this);
    }

    bool IsLeapYear()
    {
        return IsLeapYear(_Year);
    }

    short NumberOfDaysInAYear()
    {
        return NumberOfDaysInAYear(_Year);
    }

    short NumberOfHoursInAYear()
    {
        return NumberOfHoursInAYear(_Year);
    }

    int NumberOfMinutesInAYear()
    {
        return NumberOfMinutesInAYear(_Year);
    }

    int NumberOfSecondsInAYear()
    {
        return NumberOfSecondsInAYear();
    }

    short NumberOfDaysInAMonth()
    {
        return NumberOfDaysInAMonth(_Month, _Year);
    }

    short NumberOfHoursInAMonth()
    {
        return NumberOfDaysInAMonth(_Month, _Year) * 24;
    }

    int NumberOfMinutesInAMonth()
    {
        return NumberOfHoursInAMonth(_Month, _Year) * 60;
    }

    int NumberOfSecondsInAMonth()
    {
        return NumberOfMinutesInAMonth(_Month, _Year) * 60;
    }

    short DayOfWeekOrder()
    {
        return DayOfWeekOrder(_Day, _Month, _Year);
    }

    string DayShortName()
    {
        string arrDayNames[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

        return arrDayNames[DayOfWeekOrder(_Day, _Month, _Year)];
    }

    string MonthShortName()
    {
        return MonthShortName(_Month);
    }

    void PrintMonthCalendar()
    {
        PrintMonthCalendar(_Month, _Year);
    }

    void PrintYearCalendar()
    {
        return PrintYearCalendar(_Year);
    }

    short DaysFromTheBeginingOfTheYear()
    {
        return DaysFromTheBeginingOfTheYear(_Day, _Month, _Year);
    }

    bool IsDateBeforeDate2(clsDate Date2)
    {
        // note: *this sends the current object :-)
        return IsDate1BeforeDate2(*this, Date2);
    }

    bool IsDateEqualDate2(clsDate Date2)
    {
        return IsDate1EqualDate2(*this, Date2);
    }

    bool IsLastDayInMonth()
    {
        return IsLastDayInMonth(*this);
    }

    void AddOneDay()
    {
        *this = AddOneDay(*this);
    }

    int GetDifferenceInDays(clsDate Date2, bool IncludeEndDay = false)
    {
        return GetDifferenceInDays(*this, Date2, IncludeEndDay);
    }

    void IncreaseDateByOneWeek()
    {
        IncreaseDateByOneWeek(*this);
    }

    void IncreaseDateByXWeeks(short Weeks)
    {
        IncreaseDateByXWeeks(Weeks, *this);
    }

    void IncreaseDateByOneMonth()
    {
        IncreaseDateByOneMonth(*this);
    }

    void IncreaseDateByXMonths(short Months)
    {
        IncreaseDateByXMonths(Months, *this);
    }

    void IncreaseDateByXDays(short Days)
    {
        IncreaseDateByXDays(Days, *this);
    }

    void IncreaseDateByOneYear()
    {
        IncreaseDateByOneYear(*this);
    }

    void IncreaseDateByXYears(short Years)
    {
        IncreaseDateByXYears(Years);
    }

    void IncreaseDateByOneDecade()
    {
        IncreaseDateByOneDecade(*this);
    }

    void IncreaseDateByXDecades(short Decade)
    {
        IncreaseDateByXDecades(Decade, *this);
    }

    void IncreaseDateByOneCentury()
    {
        IncreaseDateByOneCentury(*this);
    }

    clsDate IncreaseDateByOneMillennium()
    {
        IncreaseDateByOneMillennium(*this);
    }

    void DecreaseDateByOneDay()
    {
        DecreaseDateByOneDay(*this);
    }

    void DecreaseDateByOneWeek()
    {
        DecreaseDateByOneWeek(*this);
    }

    void DecreaseDateByXWeeks(short Weeks)
    {
        DecreaseDateByXWeeks(Weeks, *this);
    }

    void DecreaseDateByOneMonth()
    {
        DecreaseDateByOneMonth(*this);
    }

    void DecreaseDateByXDays(short Days)
    {
        DecreaseDateByXDays(Days, *this);
    }

    void DecreaseDateByXMonths(short Months)
    {
        DecreaseDateByXMonths(Months, *this);
    }

    void DecreaseDateByOneYear()
    {
        DecreaseDateByOneYear(*this);
    }

    void DecreaseDateByXYears(short Years)
    {
        DecreaseDateByXYears(Years, *this);
    }

    void DecreaseDateByOneDecade()
    {
        DecreaseDateByOneDecade(*this);
    }

    void DecreaseDateByXDecades(short Decades)
    {
        DecreaseDateByXDecades(Decades, *this);
    }

    void DecreaseDateByOneCentury()
    {
        DecreaseDateByOneCentury(*this);
    }

    void DecreaseDateByOneMillennium()
    {
        DecreaseDateByOneMillennium(*this);
    }

    short IsEndOfWeek()
    {
        return IsEndOfWeek(*this);
    }

    bool IsWeekEnd()
    {
        return IsWeekEnd(*this);
    }

    bool IsBusinessDay()
    {
        return IsBusinessDay(*this);
    }

    short DaysUntilTheEndOfWeek()
    {
        return DaysUntilTheEndOfWeek(*this);
    }

    short DaysUntilTheEndOfMonth()
    {
        return DaysUntilTheEndOfMonth(*this);
    }

    short DaysUntilTheEndOfYear()
    {
        return DaysUntilTheEndOfYear(*this);
    }

    bool IsDateAfterDate2(clsDate Date2)
    {
        return IsDate1AfterDate2(*this, Date2);
    }

    enDateCompare CompareDates(clsDate Date2)
    {
        return CompareDates(*this, Date2);
    }
};
