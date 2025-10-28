//
// Created by hrabar on 6/9/25.
//

#ifndef BIQUAD_H
#define BIQUAD_H

class Biquad {


public:
    void reset() {
        x_z1 = x_z2 = y_z1 = y_z2 = 0.0;
    }

    void setCoefficients(double a0, double a1, double a2, double b1, double b2);

    double processSample(double xn);
private:
    //coeffs
    double a0 = 0.0, a1 = 0.0, a2 = 0.0;
    double b1 = 0.0, b2 = 0.0;

    // delays/states
    double x_z1 = 0, x_z2 = 0;
    double y_z1 = 0, y_z2 = 0;


};



#endif //BIQUAD_H
