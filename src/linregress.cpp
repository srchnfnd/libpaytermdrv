/*
 * battery2.cc
 *
 *  Created on: Sep 8, 2018
 *      Author: yhkim
 */

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

#include "linregress.h"

/*
 * 아래의 LinRegressSample에 테스트를 통해 수집한 데이터를 넣고 컴파일, 실행하여
 * 기울기와 절편을 구한다음 battery_get_level() 함수에 적용한다.
 * 샘플이 너무 많으면 오버플로 발생 가능성 20개정도로 충분
 *
 * 컴파일 방법
 * g++ -std=c++11  linregress.cpp
 */


double calc_slope(const std::vector<double>& x, const std::vector<double>& y, double &inter) {

    const double n     = x.size();
    const double s_x   = std::accumulate(x.begin(), x.end(), 0.0);
    const double s_y   = std::accumulate(y.begin(), y.end(), 0.0);
    const double s_xx  = std::inner_product(x.begin(), x.end(), x.begin(), 0.0);
    const double s_xy  = std::inner_product(x.begin(), x.end(), y.begin(), 0.0);
    const double numer = n * s_xy - s_x * s_y;  // The same regardless of inversion (both terms here are commutative)
    const double denom = n * s_xx - s_x * s_x;  // Will change if inverted; use this for now
    double       a;

    if (denom == 0) a = 2;  // If slope is vertical, force variable inversion calculation
    else a = numer / denom;

    if (std::abs(a) > 1) {  // Redo with variable inversion if slope is steeper than 1
        const double s_yy = std::inner_product(y.begin(), y.end(), y.begin(), 0.0);
        const double new_denom = n * s_yy - s_y * s_y;
        a = new_denom / numer;  // Invert the fraction because we've mirrored it around x=y
    }

    inter =  (s_y - a * s_x) / x.size();

    return a;
}



double linregress(LinRegressSample data[], int sample_size, double *intercept) {
    std::vector<double> x_;
    std::vector<double> y_;

    for(int i=0; i < sample_size; i++) {
    	x_.push_back(data[i].x);
    	y_.push_back(data[i].y);
    }
    double inter;
    double sl = calc_slope(x_, y_, inter);

    if(intercept)
    	*intercept = inter;

    return sl;
}


static LinRegressSample data[] =
{
		{715, 5}, {740, 10}, {754, 15}, {770, 20}, {776, 25},
		{781, 30}, {784, 35}, {786, 40}, {789, 45}, {794, 50},
		{797, 55}, {800, 60}, {805, 65}, {811, 70}, {818, 75},
		{826, 80}, {834, 85}, {842, 90}, {851, 95},	{865, 100},
};
static double	slope		= 0;
static double	intercept	= 0;


int main() {
	slope = linregress(data, sizeof(data)/sizeof(data[0]), &intercept);
	std::cout << "slope=" << slope << ", intercept=" << intercept << std::endl;
}
