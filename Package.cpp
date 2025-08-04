#include "Package.h"
#include <cstring>
#include <stdexcept>
#include <iostream>
using namespace std;


Package::Package(const char* nombre_remi, const char* direccion_remi, const char* ciudad_remi, const char* estado_remi, int CP_remi,
                 const char* nombre_desti, const char* direccion_desti, const char* ciudad_desti, const char* estado_desti, int CP_desti,
                 double peso, double costo, const char* code) 
{
    setNameRemi(nombre_remi);
    setAddresRemi(direccion_remi);
    setCityRemi(ciudad_remi);
    setStateRemi(estado_remi);
    setZIPRemi(CP_remi);
    setNameDesti(nombre_desti);
    setAddresDesti(direccion_desti);
    setCityDesti(ciudad_desti);
    setStateDesti(estado_desti);
    setZIPDesti(CP_desti);
    setWeight(peso);
    setCost(costo);
    setID(code);
}

Package::Package(){
    name_remi[0]='\0';
    addres_remi[0]='\0';
    city_remi[0]='\0';
    state_remi[0]='\0';
    ZIP_remi=0;
    name_desti[0]='\0';
    addres_desti[0]='\0';
    city_desti[0]='\0';
    state_desti[0]='\0';
    ZIP_desti=0;
    weight=0;
    cost=0;
    ID[0]='\0';
}

void Package::setNameRemi(const char* value) 
{ 
    for (int i = 0; i < 29 && value[i] != '\0'; ++i) 
    name_remi[i] = value[i];
    
    name_remi[29] = '\0';
}

void Package::setAddresRemi(const char* value) 
{ 
    for (int i = 0; i < 29 && value[i] != '\0'; ++i) 
    addres_remi[i] = value[i];
    
    addres_remi[29] = '\0';
}

void Package::setCityRemi(const char* value) 
{ 
    for (int i = 0; i < 29 && value[i] != '\0'; ++i) 
    city_remi[i] = value[i];
    
    city_remi[29] = '\0';
}

void Package::setStateRemi(const char* value) 
{ 
    for (int i = 0; i < 29 && value[i] != '\0'; ++i) 
    state_remi[i] = value[i];
    
    state_remi[29] = '\0';
}

void Package::setZIPRemi(int value) {
    if (value > 0) ZIP_remi = value;
    else throw invalid_argument("ZIP remitente invalido");
}

void Package::setNameDesti(const char* value) 
{ 
    for (int i = 0; i < 29 && value[i] != '\0'; ++i) 
    name_desti[i] = value[i];
    
    name_desti[29] = '\0';
}

void Package::setAddresDesti(const char* value) 
{ 
    for (int i = 0; i < 29 && value[i] != '\0'; ++i) 
    addres_desti[i] = value[i];
    
    addres_desti[29] = '\0';
}

void Package::setCityDesti(const char* value) 
{ 
    for (int i = 0; i < 29 && value[i] != '\0'; ++i) 
    city_desti[i] = value[i];
    
    city_desti[29] = '\0';
}

void Package::setStateDesti(const char* value) 
{ 
    for (int i = 0; i < 29 && value[i] != '\0'; ++i) 
    state_desti[i] = value[i];
    
    state_desti[29] = '\0';
}

void Package::setZIPDesti(int value) {
    if (value > 0) ZIP_desti = value;
    else throw invalid_argument("ZIP destinatario invalido");
}

void Package::setWeight(double value) {
    if (value > 0) weight = value;
    else throw invalid_argument("Peso invalido");
}

void Package::setCost(double value) {
    if (value > 0) cost = value;
    else throw invalid_argument("Costo invalido");
}

void Package::setID(const char* value) 
{ 
    for (int i = 0; i < 29 && value[i] != '\0'; ++i) 
    ID[i] = value[i];
    
    ID[29] = '\0';
}

const char* Package::getNameRemi() const 
{ return name_remi; }

const char* Package::getAddresRemi() const 
{ return addres_remi; }

const char* Package::getCityRemi() const 
{ return city_remi; }

const char* Package::getStateRemi() const 
{ return state_remi; }

int Package::getZIPRemi() const 
{ return ZIP_remi; }

const char* Package::getNameDesti() const 
{ return name_desti; }

const char* Package::getAddresDesti() const 
{ return addres_desti; }

const char* Package::getCityDesti() const 
{ return city_desti; }

const char* Package::getStateDesti() const 
{ return state_desti; }

int Package::getZIPDesti() const 
{ return ZIP_desti; }

double Package::getWeight() const 
{ return weight; }

double Package::getCost() const 
{ return cost; }

const char* Package::getID() const 
{ return ID; }

double Package::CalculateCost() const {
    return cost * weight;
}

ostream& operator<<(ostream& output, const Package& paquete)
{
        output << "-------------------------------------------" << endl;
    
        output << "Remitente:\n";
        output << "  Nombre: " << paquete.name_remi << endl;
        output << "  Direccion: " << paquete.addres_remi << ", " << paquete.city_remi
             << ", " << paquete.state_remi << ", ZIP: " << paquete.ZIP_remi << endl;
    
        output << "Destinatario:\n";
        output << "  Nombre: " << paquete.name_desti<< endl;
        output << "  Direccion: " << paquete.addres_desti << ", " << paquete.city_desti
             << ", " << paquete.state_desti << ", ZIP: " << paquete.ZIP_desti<< endl;
    
        output << "Peso del paquete: " << paquete.weight << " onzas" << endl;
        output<< "Costo por onza: $" << paquete.cost << endl;
        output<< "Costo de Envio: $"<< paquete.CalculateCost() << endl;
    
        cout << "-------------------------------------------\n" << endl;
        return output;

}

istream& operator>>(istream& input, Package& output)
{
    cout << "Nombre del remitente: ";
    input >> output.name_remi;

    cout << "Dirección del remitente: ";
    input >> output.addres_remi;

    cout << "Ciudad del remitente: ";
    input >> output.city_remi;

    cout << "Provincia del remitente: ";
    input >> output.state_remi;

    cout << "Código postal del remitente: ";
    input >> output.ZIP_remi;

    cout << "Nombre del destinatario: ";
    input >> output.name_desti;

    cout << "Dirección del destinatario: ";
    input >> output.addres_desti;

    cout << "Ciudad del destinatario: ";
    input >> output.city_desti;

    cout << "Provincia del destinatario: ";
    input >> output.state_desti;

    cout << "Código postal del destinatario: ";
    input >> output.ZIP_desti;

    cout << "Peso del paquete: ";
    input >> output.weight;

    cout << "Costo por unidad de peso: ";
    input >> output.cost;

    cout << "ID del paquete: ";
    input >> output.ID;

    return input;
}

bool Package::operator>(const Package& other) const {
    if (CalculateCost() > other.CalculateCost()) 
        return true;
    else if (CalculateCost() == other.CalculateCost()) 
        return weight > other.weight;
        else
        return false;
}

bool Package::operator>=(const Package& other) const {
    return (*this > other || *this == other);
}

bool Package::operator==(const Package& other) const {
    return CalculateCost() == other.CalculateCost();
}

bool Package::operator!=(const Package& other) const {
    return !(*this == other);
}

const char*  Package::getTipo() const {
    return "Standard";
}