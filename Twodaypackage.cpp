#include "Twodaypackage.h"
#include <stdexcept>
#include <iostream>
#include "Package.h"

TwoDayPackage::TwoDayPackage(double tarifa, const char* nombre_remi, const char* direccion_remi, const char* ciudad_remi,
    const char* estado_remi, int CP_remi,
    const char* nombre_desti, const char* direccion_desti, const char* ciudad_desti,
    const char* estado_desti, int CP_desti,
    double peso, double costo, const char* code)
    : Package(nombre_remi, direccion_remi, ciudad_remi, estado_remi, CP_remi,
              nombre_desti, direccion_desti, ciudad_desti, estado_desti, CP_desti,
              peso, costo, code)
{
    setFlat_fee(tarifa);
}

void TwoDayPackage::setFlat_fee(double tarifa) {
    if (tarifa > 0)
        flat_fee = tarifa;
    else
        throw invalid_argument("Error: El numero ingresado es negativo");
}

double TwoDayPackage::getFlat_fee() const {
    return flat_fee;
}

double TwoDayPackage::CalculateCost() const {
    return getCost() * getWeight() + flat_fee;
}

const char* TwoDayPackage::getTipo() const  {
    return "TwoDay";
}