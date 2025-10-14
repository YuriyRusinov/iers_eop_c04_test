#include <cmath>
#include "eopdata.h"

EOPData::EOPData(int32_t idval, double mjd_val, double xp, double yp, double ut1utc, double lodvalue, double dx, double dy) :
    id(idval),
    mjd(mjd_val),
    date_utc(calc(mjd_val)),
    x_pole(xp),
    y_pole(yp),
    ut1_utc(ut1utc),
    lod(lodvalue),
    dX_iau2000a(dx),
    dY_iau2000a(dy),
    err_x_pole(std::nullopt),
    err_y_pole(std::nullopt),
    err_ut1_utc(std::nullopt),
    err_lod(std::nullopt),
    err_dX(std::nullopt),
    err_dY(std::nullopt)
{
}

EOPData::EOPData(int32_t idval, double mjd_val, double xp, double yp, double ut1utc, double lodvalue, double dx, double dy, double errXPole, double errYPole, double errUt1Utc, double errLod, double errDX, double errDY)
    : EOPData(idval, mjd_val, xp, yp, ut1utc, lodvalue, dx, dy)
{
    err_x_pole = errXPole;
    err_y_pole = errYPole;
    err_ut1_utc = errUt1Utc;
    err_lod = errLod;
    err_dX = errDX;
    err_dY = errDY;
}

SimpleDate EOPData::calc(double mjd) {
    double jd = mjd + 2400000.5;
    
    // Jean Meeus algorithm from "Astronomical Algorithms"
    double jd_adj = jd + 0.5;  // Adjust to start of day
    int z = static_cast<int>(jd_adj);      // Integer part
    double f = jd_adj - z;                // Fractional part
    
    int alpha, a, b, c, d, e;
    
    if (z < 2299161) {
        // Julian calendar (before Gregorian reform)
        a = z;
    } else {
        // Gregorian calendar
        alpha = static_cast<int>((z - 1867216.25) / 36524.25);
        a = z + 1 + alpha - alpha / 4;
    }
    
    b = a + 1524;
    c = static_cast<int>((b - 122.1) / 365.25);
    d = static_cast<int>(365.25 * c);
    e = static_cast<int>((b - d) / 30.6001);
    
    double day_decimal = b - d - static_cast<int>(30.6001 * e) + f;
    int day = static_cast<int>(day_decimal);
    
    int month = (e < 14) ? e - 1 : e - 13;
    int year = (month > 2) ? c - 4716 : c - 4715;
    
    // Handle astronomical year numbering (year 0 exists)
    if (year <= 0) {
        year = year - 1;  // 0 → -1 (1 BC), -1 → -2 (2 BC), etc.
    }
    
    return SimpleDate(year, month, day);
}

std::istream& operator>> (std::istream& f, EOPData& eop) {
    int yyyy;
    int mm;
    int dd;
    double err_xp, err_yp, err_ut1utc, err_lod, errdX, errdY;
    f >> yyyy >> mm >> dd >> eop.mjd >> eop.x_pole >> eop.y_pole >> eop.ut1_utc >> eop.lod >> eop.dX_iau2000a >> eop.dY_iau2000a
     >> err_xp >> err_yp >> err_ut1utc >> err_lod >> errdX >> errdY;
    eop.err_x_pole = err_xp;
    eop.err_y_pole = err_yp;
    eop.err_ut1_utc = err_ut1utc;
    eop.err_lod = err_lod;
    eop.err_dX = errdX;
    eop.err_dY = errdY;
    eop.date_utc = SimpleDate(yyyy, mm, dd);
    return f;
}

std::ostream& operator<< (std::ostream& f, const EOPData& eop) {
    f << eop.date_utc.year << ' ' << eop.date_utc.month << ' ' << eop.date_utc.day << ' '
      << std::fixed << std::setprecision(0) << eop.mjd << ' '
      << std::fixed << std::setprecision(6) << eop.x_pole << ' '
      << std::fixed << std::setprecision(6) << eop.y_pole << ' ' 
      << std::fixed << std::setprecision(7) << eop.ut1_utc << ' '
      << std::fixed << std::setprecision(7) << eop.lod << ' ' 
      << std::fixed << std::setprecision(6) << eop.dX_iau2000a << ' '
      << std::fixed << std::setprecision(6) << eop.dY_iau2000a << ' '
      << std::fixed << std::setprecision(6) << (eop.err_x_pole.has_value() ? eop.err_x_pole.value() : 0.0) << ' '
      << std::fixed << std::setprecision(6) << (eop.err_y_pole.has_value() ? eop.err_y_pole.value() : 0.0) << ' '
      << std::fixed << std::setprecision(7) << (eop.err_ut1_utc.has_value() ? eop.err_ut1_utc.value() : 0.0) << ' '
      << std::fixed << std::setprecision(7) << (eop.err_lod.has_value() ? eop.err_lod.value() : 0.0) << ' '
      << std::fixed << std::setprecision(6) << (eop.err_dX.has_value() ? eop.err_dX.value() : 0.0) << ' '
      << std::fixed << std::setprecision(6) << (eop.err_dY.has_value() ? eop.err_dY.value() : 0.0);
    return f;
}
