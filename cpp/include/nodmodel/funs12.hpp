#pragma once

namespace nodmodel {
namespace funs12 {

// Rate-law equations, mirroring MATLAB kineticmodel/funs12.m.

// Irreversible reactions
inline double Function_for_1sub_ternary(double A, double Km, double Vmax) {
    return Vmax * A / (Km + A);
}

// Random Bi Bi: A+B -> C+D
inline double Function_for_2sub(double A, double B, double Vmax, double KmA,
                                double KmB) {
    return Vmax * A * B / ((A + KmA) * (B + KmB));
}

// 2-substrate ternary
inline double Function_for_2sub_ternary(double A, double B, double Vmax,
                                        double Kd, double KmA, double KmB) {
    return Vmax * A * B / (Kd * KmB + KmB * A + KmA * B + A * B);
}

// ping-pong
inline double Function_for_2sub_pingpong(double A, double B, double Vmax,
                                         double KmA, double KmB) {
    return Vmax * A * B / (KmB * A + KmA * B + A * B);
}

// Reversible reactions
// 1-substrate-1-product: A <=> B
inline double Function_for_Revers1(double A, double B, double Vmax, double KmA,
                                   double KmB, double Keq) {
    return Vmax * (A - B / Keq) / KmA / (1 + A / KmA + B / KmB);
}

// 1-substrate-2-product: A <=> B+C
inline double Function_for_Revers12(double A, double B, double C, double Vmax,
                                    double KmA, double KmB, double KmC,
                                    double Keq) {
    return Vmax * (A - B * C / Keq) / KmA /
           (1 + A / KmA + B / KmB + C / KmC + B * C / (KmB * KmC));
}

// 2-substrate-1-product: A+B <=> C
inline double Function_for_Revers21(double A, double B, double C, double Vmax,
                                    double KmA, double KmB, double KmC,
                                    double Keq) {
    return Vmax * (A * B - C / Keq) / (KmA * KmB) /
           ((1 + A / KmA) * (1 + B / KmB) + (1 + C / KmC) - 1);
}

// 2-substrate-2-product: A+B <=> C+D
inline double Function_for_Revers22(double A, double B, double C, double D,
                                    double Vmax, double KmA, double KmB,
                                    double KmC, double KmD, double Keq) {
    return Vmax * (A * B - C * D / Keq) / (KmA * KmB) /
           (1 + A / KmA + B / KmB + C / KmC + D / KmD + A * B / (KmA * KmB) +
            C * D / (KmC * KmD));
}

// pingpong Bi Bi
inline double PingpongBiBi(double A, double B, double C, double D, double Keq,
                           double Vf, double Vr, double KmA, double KmB,
                           double KmC, double KmD, double KiA, double KiD) {
    return Vf * (A * B - C * D / Keq) /
           (A * B + KmB * A + KmA * B * (1 + D / KiD) +
            Vf / (Vr * Keq) * (KmD * C * (1 + A / KiA) + D * (KmC + C)));
}

// PP pathway
inline double Function_for_Den(double GAP, double F6P, double S7P, double X5P,
                               double E4P, double R5P, double TKT1_KmGAP,
                               double TKT1_KmF6P, double TKT2_KmS7P,
                               double TKT2_KmGAP, double TKT2_KmP5P,
                               double TKT1_KmP5P) {
    return 1 + (1 + GAP / TKT1_KmGAP) * (F6P / TKT1_KmF6P + S7P / TKT2_KmS7P) +
           GAP / TKT2_KmGAP +
           1 / TKT2_KmP5P * (X5P * (1 + E4P * R5P / TKT1_KmP5P) + E4P + R5P);
}

// TKT1: GAP+F6P <=> E4P+X5P
inline double Function_for_TKT1(double F6P, double GAP, double E4P, double X5P,
                                double Vmax, double Keq, double TKT2_KmP5P,
                                double TKT1_KmP5P, double Den) {
    return Vmax * (F6P * GAP * Keq - E4P * X5P) /
           (TKT2_KmP5P * TKT1_KmP5P * Den);
}

// TKT2: GAP+S7P <=> R5P+X5P
inline double Function_for_TKT2(double S7P, double GAP, double R5P, double X5P,
                                double Vmax, double Keq, double TKT2_KmP5P,
                                double TKT1_KmP5P, double Den) {
    return Vmax * (S7P * GAP * Keq - R5P * X5P) /
           (TKT2_KmP5P * TKT1_KmP5P * Den);
}

}  // namespace funs12
}  // namespace nodmodel
