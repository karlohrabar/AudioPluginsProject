//
// Created by hrabar on 6/9/25.
//

#include "Biquad.h"

void Biquad::setCoefficients(double a0, double a1, double a2, double b1, double b2) {
    this->a0 = a0;
    this->a1 = a1;
    this->a2 = a2;
    this->b1 = b1;
    this->b2 = b2;

}

double Biquad::processSample(double xn) {

    double yn = a0 * xn +
        a1 * x_z1 + a2 * x_z2 - b1 * y_z1 - b2 * y_z2;

    x_z2 = x_z1;
    x_z1 = xn;

    y_z2 = y_z1;
    y_z1 = yn;

    return yn;

}

