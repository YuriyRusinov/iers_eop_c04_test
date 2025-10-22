#pragma once

#include <array>

struct SimpleDate {
    int year;
    int month;
    int day;
    
    SimpleDate() : year(0), month(0), day(0) {}
    SimpleDate(int y, int m, int d) : year(y), month(m), day(d) {}
    
    bool is_valid() const {
        if ( year < 0  || year > 2200 || month < 1 || month > 12 )
            return false;
        static const std::array<int, 12> day_in_month{31,28,31,30,31,30,31,31,30,31,30,31};
        bool is_leap_year ( year/400*400 == year || (year/4*4==year && year/100*100 != year) );
        if( month == 2 ) {
            return day >= 1 && day <= day_in_month[month-1]+(is_leap_year ? 1 : 0);
        }
        return day >= 1 && day <=day_in_month[month-1];
    }
    
    std::string to_string() const {
        std::ostringstream oss;
        oss << std::setw(4) << std::setfill('0') << year << "-"
            << std::setw(2) << std::setfill('0') << month << "-"
            << std::setw(2) << std::setfill('0') << day;
        return oss.str();
    }
    
    bool operator==(const SimpleDate& other) const {
        return year == other.year && month == other.month && day == other.day;
    }

    bool operator< (const SimpleDate& other) const {
        if( year != other.year )
            return year < other.year;
        else if( month != other.month )
            return month < other.month;
        else
            return day < other.day;
    }
};


