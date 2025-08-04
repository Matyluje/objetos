#ifndef TWODAYPACKAGE_H
#define TWODAYPACKAGE_H
#include <iostream>
#include <cstring>
#include "Package.h"
using namespace std;
class TwoDayPackage : public Package 
{
private:
    double flat_fee;

public:
    TwoDayPackage(double tarifa, const char* nombre_remi, const char* direccion_remi, const char* ciudad_remi, const char* estado_remi, int CP_remi,
                  const char* nombre_desti, const char* direccion_desti, const char* ciudad_desti, const char* estado_desti, int CP_desti,
                  double peso, double costo, const char* code);

    void setFlat_fee(double tarifa);
    double getFlat_fee() const;

    double CalculateCost() const override;

    const char* getTipo() const override;
};

#endif
