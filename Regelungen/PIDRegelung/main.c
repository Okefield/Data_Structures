//
// Created by peter on 10/28/26.
//

#include <stdio.h>

typedef struct {
    double Kp, Ki, Kd;
    double integral;
    double letzter_fehler;
} PIDRegler;


void pid_init(PIDRegler *pid, double Kp, double Ki, double Kd) {
    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;
    pid->integral = 0.0;
    pid->letzter_fehler = 0.0;
}
double pid_berechnen(PIDRegler *pid, double sollwert, double messwert, double dt) {
    double fehler = sollwert - messwert;


    double P = pid->Kp * fehler;

    pid->integral += fehler * dt;
    double I = pid->Ki * pid->integral;


    double D = pid->Kd * ((fehler - pid->letzter_fehler) / dt);

    pid->letzter_fehler = fehler;


    double u = P + I + D;


    if (u > 1.0) u = 1.0;
    if (u < 0.0) u = 0.0;

    return u;
}


int main() {
    const double sollwert = 21.0;
    const double T_umgebung = 5.0;
    const double verlust = 0.0005;
    const double heizleistung = 0.015;
    const double dt = 1.5;

    double messwert = 15.0;
    double stellwert = 0.0;

    PIDRegler regler;
    pid_init(&regler, 0.5, 0.0005, 5.0);

    const double gesamtzeit = 3 * 3600;
    int schritte = (int)(gesamtzeit / dt);

    printf("Zeit,Sollwert,Istwert,Stellwert\n");

    for (int i = 0; i <= schritte; i++) {
        double zeit = i * dt;

        stellwert = pid_berechnen(&regler, sollwert, messwert, dt);
        printf("%.1f,%.2f,%.2f,%.4f\n", zeit, sollwert, messwert, stellwert);

        double delta_T = (heizleistung * stellwert - verlust * (messwert - T_umgebung)) * dt;
        messwert += delta_T;
    }

    return 0;
}