#include "Overnightpackage.h"
#include <stdexcept>
#include <iostream>
#include "Package.h"

OverNightPackage::OverNightPackage(double tarifa, const char* nombre_remi, const char* direccion_remi, const char* ciudad_remi,
    const char* estado_remi, int CP_remi,
    const char* nombre_desti, const char* direccion_desti, const char* ciudad_desti,
    const char* estado_desti, int CP_desti,
    double peso, double costo, const char* code)
    : Package(nombre_remi, direccion_remi, ciudad_remi, estado_remi, CP_remi,
              nombre_desti, direccion_desti, ciudad_desti, estado_desti, CP_desti,
              peso, costo, code)
{
    setAdditional_fee(tarifa);
}

void OverNightPackage::setAdditional_fee(double tarifa) {
    if (tarifa > 0)
        additional_fee = tarifa;
    else
        throw invalid_argument("Error: El numero ingresado es negativo");
}

double OverNightPackage::getAdditional_fee() const {
    return additional_fee;
}

double OverNightPackage::CalculateCost() const {
    return (getCost() + additional_fee) * getWeight();
}

const char* OverNightPackage:: getTipo() const{
    return "OverNight";
}
