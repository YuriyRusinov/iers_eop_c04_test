#pragma once

#include <cstdint>
#include <chrono>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <optional>
#include <vector>

#include "sdate.h"

class EOPData {
public:
    int32_t id{0};
    double mjd{0.0};
    SimpleDate date_utc;
    double x_pole{0.0};
    double y_pole{0.0};
    double ut1_utc{0.0};
    double lod{0.0};
    double dX_iau2000a{0.0};
    double dY_iau2000a{0.0};
    std::optional<double> err_x_pole{0.0};
    std::optional<double> err_y_pole{0.0};
    std::optional<double> err_ut1_utc{0.0};
    std::optional<double> err_lod{0.0};
    std::optional<double> err_dX{0.0};
    std::optional<double> err_dY{0.0};

    EOPData() = default;
    EOPData(int32_t idval, double mjd_val, double xp, double yp, double ut1utc, double lodvalue, double dx, double dy);
    EOPData(int32_t idval, double mjd_val, double xp, double yp, double ut1utc, double lodvalue, double dx, double dy, double errXPole, double errYPole, double errUt1Utc, double errLod, double errDX, double errDY);
    void setMjd( double mjd_val ) { mjd = mjd_val; date_utc = calc(mjd_val); }
    friend std::istream& operator>> (std::istream& f, EOPData& eop);
    friend std::ostream& operator<< (std::ostream& f, const EOPData& eop);
private:
    SimpleDate calc(double mjd);
};

class EOPSeries : public std::vector< EOPData > {
};
