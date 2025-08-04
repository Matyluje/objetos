#ifndef PACKAGE_H
#define PACKAGE_H
#include <iostream>
#include <cstring>
using namespace std;

class Package {
    friend ostream& operator<<(ostream& output, const Package& input);
    friend istream& operator>>(istream& input, Package& output);

private:
    char name_remi[30];
    char addres_remi[30];
    char city_remi[30];
    char state_remi[30];
    int ZIP_remi;
    char name_desti[30];
    char addres_desti[30];
    char city_desti[30];
    char state_desti[30];
    int ZIP_desti;
    double weight;
    double cost;
    char ID[30];

public:

    Package(const char*, const char*, const char*, const char*, int,
            const char*, const char*, const char*, const char*, int,
            double, double, const char*);

    Package();

    void setNameRemi(const char*);
    void setAddresRemi(const char*);
    void setCityRemi(const char*);
    void setStateRemi(const char*);
    void setZIPRemi(int);
    void setNameDesti(const char*);
    void setAddresDesti(const char*);
    void setCityDesti(const char*);
    void setStateDesti(const char*);
    void setZIPDesti(int);
    void setWeight(double);
    void setCost(double);
    void setID(const char*);

    const char* getNameRemi() const;
    const char* getAddresRemi() const;
    const char* getCityRemi() const;
    const char* getStateRemi() const;
    int getZIPRemi() const;
    const char* getNameDesti() const;
    const char* getAddresDesti() const;
    const char* getCityDesti() const;
    const char* getStateDesti() const;
    int getZIPDesti() const;
    double getWeight() const;
    double getCost() const;
    const char* getID() const;

    virtual double CalculateCost() const;
    bool operator>(const Package& other) const;
    bool operator>=(const Package& other) const;
    bool operator==(const Package& other) const;
    bool operator!=(const Package& other) const;

    virtual const char* getTipo() const;
};

#endif
