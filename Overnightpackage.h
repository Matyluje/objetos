#ifndef OVERNIGHTPACKAGE_H
#define OVERNIGHTPACKAGE_H
#include <iostream>
#include <cstring>
#include "Package.h"

class OverNightPackage : public Package {
private:
    double additional_fee;

public:
    OverNightPackage(double tarifa,
                     const char* nombre_remi, const char* direccion_remi, const char* ciudad_remi, const char* estado_remi, int CP_remi,
                     const char* nombre_desti, const char* direccion_desti, const char* ciudad_desti, const char* estado_desti, int CP_desti,
                     double peso, double costo, const char* code);

    void setAdditional_fee(double tarifa);
    double getAdditional_fee() const;

    double CalculateCost() const override;

    const char* getTipo() const override;
};

#endif
