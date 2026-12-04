#pragma once
#include <locale>

class CommaPunct : public std::numpunct<char>
{
public:
    char do_thousands_sep() const override
    {
        return ',';
    }


    std::string do_grouping() const override
    {
	    return "\3";
    }
};

inline const std::locale CommaLocale()
{
    static const std::locale commaLocale(std::locale::classic(), new CommaPunct());
    return commaLocale;
}
