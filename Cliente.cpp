#include <iostream>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cmath>

#include "Package.h"
#include "Twodaypackage.h"
#include "Overnightpackage.h"

using namespace std;

map<string, Package*> paquetes;

void imprimirPresentacion();
void crearArchivoCSVInicial();
map<string, Package*> cargarPaquetesDesdeCSV(const string& nombreArchivo);
map<string, Package*> cargarDesdeArchivoBinario(const string& nombreArchivo);
void guardarEnArchivoBinario(const map<string, Package*>& paquetes, const string& nombreArchivo);
void mostrarTodosLosPaquetes(const map<string, Package*>& paquetes);  
void ordenTipoPaquete(map<string, Package*>& paquetes);
void ordenCostoEnvio(map<string, Package*>& paquetes);
void extraerModificar(map<string, Package*>& paquetes);
void limpiarPaquetes(map<string, Package*>& paquetes);


int main(int argc, char const *argv[]) {
    imprimirPresentacion();
    
    int opcion;
    do {
        cout << "\n========== MENÚ PRINCIPAL ==========\n";
        cout << "1. Crear archivo CSV con 15 datos iniciales\n";
        cout << "2. Cargar en un contenedor map cada paquete\n";
        cout << "3. Listar datos y calcular costo total\n";
        cout << "4. Grabar todos los datos en un archivo binario\n";
        cout << "5. Vaciar map y recargar desde archivo binario\n";
        cout << "6. Imprimir paquetes ordenados por tipo\n";
        cout << "7. Imprimir paquetes ordenados por costo de envío\n";
        cout << "8. Extraer y modificar un paquete de cada tipo\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;

        switch(opcion) {
            case 1:
                crearArchivoCSVInicial();
                break;
            case 2:
                cout << "Cargando map...\n";
                paquetes = cargarPaquetesDesdeCSV("datos.csv");
                cout << "Paquetes cargados correctamente.\n";
                break;
            case 3:
                cout << "Listando datos...\n";
                mostrarTodosLosPaquetes(paquetes);
                break;
            case 4:
                cout << "Grabando en binario...\n";
                guardarEnArchivoBinario(paquetes, "paquetes.dat");
                break;
            case 5:
                cout << "Vaciando map y recargando desde binario...\n";
                limpiarPaquetes(paquetes);
                paquetes = cargarDesdeArchivoBinario("paquetes.dat");
                break;
            case 6:
                cout << "Imprimiendo paquetes ordenados por tipo...\n";
                ordenTipoPaquete(paquetes);
                break;

            case 7:
                cout << "Imprimiendo paquetes ordenados por costo...\n";
                ordenCostoEnvio(paquetes);
                break;

            case 8:
                cout << "Extrayendo y modificando...\n";
                extraerModificar(paquetes);
                break;

            case 0:
                cout << "Saliendo del programa...\n";
                limpiarPaquetes(paquetes);
                break;

            default:
                cout << "Opción inválida. Intente de nuevo.\n";
        }
    } while(opcion != 0);
    
    return 0;
}

void imprimirPresentacion() {
    cout << "=============================================\n";
    cout << "     ***  PROYECTO - PAQUETERIA  ***\n";
    cout << "=============================================\n";
    cout << "Programadores  : Edison Matias Luje\n";
    cout << "             : Andres\n";
    cout << "             : Alejandro\n";
    cout << "=============================================\n";
}

void crearArchivoCSVInicial() {
    ofstream archivo("datos.csv");
    if (!archivo) {
        cerr << "Error al crear el archivo CSV." << endl;
        return;
    }
    archivo << "tipo,nombre_s,addres_s,city_s,state_s,ZIP_s,nombre_r,addres_r,city_r,state_r,ZIP_r,weight,cost,ID,tarifa\n";
    archivo << "Normal,Juan,Calle1,Quito,Pichincha,170150,Pedro,Calle5,Cuenca,Azuay,180200,4.5,2.1,N001,\n";
    archivo << "Normal,Lucia,Avenida10,Loja,Loja,190101,Andres,Calle22,Guayaquil,Guayas,090505,3.8,1.9,N002,\n";
    archivo << "Normal,Jose,AvSiempre Viva,Quito,Pichincha,170122,Carlos,LaGasca,Ambato,Tungurahua,180150,5.0,2.0,N003,\n";
    archivo << "Normal,Elena,CalleRosa,Cuenca,Azuay,180300,Sara,CalleLuz,Manta,Manabi,130204,2.3,1.6,N004,\n";
    archivo << "Normal,Marco,CalleOlmedo,Ibarra,Imbabura,100101,Esteban,AvCristina,Loja,Loja,190102,6.2,2.2,N005,\n";
    archivo << "TwoDay,Ana,Calle2,Quito,Pichincha,170151,Luisa,Calle6,Guayaquil,Guayas,090505,3.7,1.8,T001,7.5\n";
    archivo << "TwoDay,Luis,AvenidaCentral,Loja,Loja,190110,David,CalleSur,Cuenca,Azuay,180201,4.1,2.0,T002,6.0\n";
    archivo << "TwoDay,Laura,CalleNorte,Manta,Manabi,130205,Maria,Avenida10,Quito,Pichincha,170160,5.5,2.2,T003,5.5\n";
    archivo << "TwoDay,Nicolas,AvColon,Ambato,Tungurahua,180101,Paula,Calle13,Ibarra,Imbabura,100202,3.9,2.0,T004,8.0\n";
    archivo << "TwoDay,Daniela,CalleUnion,Latacunga,Cotopaxi,050150,Fernando,CalleNueva,Loja,Loja,190101,6.0,2.1,T005,7.0\n";
    archivo << "OverNight,Jose,Calle3,Quito,Pichincha,170120,Marcos,Calle7,Ambato,Tungurahua,180150,5.2,2.5,O001,1.25\n";
    archivo << "OverNight,Sofia,Calle10,Manta,Manabi,130204,Andrea,CalleVerde,Guayaquil,Guayas,090506,4.8,2.0,O002,1.00\n";
    archivo << "OverNight,Carla,AvDelSol,Cuenca,Azuay,180202,Luis,CalleOriente,Loja,Loja,190103,3.5,2.3,O003,1.75\n";
    archivo << "OverNight,Martin,CalleZamora,Quito,Pichincha,170145,Monica,AvCentral,Ibarra,Imbabura,100104,6.1,2.4,O004,1.50\n";
    archivo << "OverNight,Raul,CallePacifico,Esmeraldas,Esmeraldas,080101,Nora,CalleSur,Manta,Manabi,130207,5.0,2.6,O005,1.20\n";
    archivo.close();
    cout << "Archivo datos.csv creado exitosamente con 15 paquetes." << endl;
}

map<string, Package*> cargarPaquetesDesdeCSV(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);
    map<string, Package*> paquetes;
    if (!archivo.is_open()) {
        cerr << "Error al abrir el archivo: " << nombreArchivo << endl;
        return paquetes;
    }
    string linea;
    getline(archivo, linea); // Salta encabezado
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string tipo, nombre_s, addres_s, city_s, state_s, ZIP_s_str;
        string nombre_r, addres_r, city_r, state_r, ZIP_r_str;
        string weight_str, cost_str, ID, tarifa_str;
        getline(ss, tipo, ',');
        getline(ss, nombre_s, ',');
        getline(ss, addres_s, ',');
        getline(ss, city_s, ',');
        getline(ss, state_s, ',');
        getline(ss, ZIP_s_str, ',');
        getline(ss, nombre_r, ',');
        getline(ss, addres_r, ',');
        getline(ss, city_r, ',');
        getline(ss, state_r, ',');
        getline(ss, ZIP_r_str, ',');
        getline(ss, weight_str, ',');
        getline(ss, cost_str, ',');
        getline(ss, ID, ',');
        getline(ss, tarifa_str, ',');
        int ZIP_s, ZIP_r;
        double weight, cost, tarifa = 0.0;
        try {
            ZIP_s = stoi(ZIP_s_str);
            ZIP_r = stoi(ZIP_r_str);
            weight = stod(weight_str);
            cost = stod(cost_str);
            if (!tarifa_str.empty()) {
                tarifa = stod(tarifa_str);
            }
        } catch (const exception& e) {
            cerr << "Error al convertir valores numéricos: " << e.what() << endl;
            continue;
        }
        if (tipo == "Normal") {
            paquetes[ID] = new Package(nombre_s.c_str(), addres_s.c_str(), city_s.c_str(), state_s.c_str(), ZIP_s,
                                       nombre_r.c_str(), addres_r.c_str(), city_r.c_str(), state_r.c_str(), ZIP_r,
                                       weight, cost, ID.c_str());
        } else if (tipo == "TwoDay") {
            paquetes[ID] = new TwoDayPackage(tarifa, nombre_s.c_str(), addres_s.c_str(), city_s.c_str(), state_s.c_str(), ZIP_s,
                                             nombre_r.c_str(), addres_r.c_str(), city_r.c_str(), state_r.c_str(), ZIP_r,
                                             weight, cost, ID.c_str());
        } else if (tipo == "OverNight") {
            paquetes[ID] = new OverNightPackage(tarifa, nombre_s.c_str(), addres_s.c_str(), city_s.c_str(), state_s.c_str(), ZIP_s,
                                                nombre_r.c_str(), addres_r.c_str(), city_r.c_str(), state_r.c_str(), ZIP_r,
                                                weight, cost, ID.c_str());
        }
    }
    archivo.close();
    return paquetes;
}

void mostrarTodosLosPaquetes(const map<string, Package*>& paquetes) {
    if (paquetes.empty()) {
        cout << "No hay paquetes cargados.\n";
        return;
    }
    double costoTotal = 0.0;
    cout << "LISTADO DE TODOS LOS PAQUETES\n";
    cout << "===========================\n\n";
    for (const auto& par : paquetes) {
        cout << *(par.second);
        double costo = par.second->CalculateCost();
        cout << "Costo total del paquete: $" << costo << endl;
        costoTotal += costo;
    }
    cout << "\n===========================\n";
    cout << "COSTO TOTAL DE TODOS LOS PAQUETES: $" << costoTotal << endl;
    cout << "===========================\n";
}

void guardarEnArchivoBinario(const map<string, Package*>& paquetes, const string& nombreArchivo) {
    ofstream archivo(nombreArchivo, ios::binary | ios::out);
    if (!archivo) {
        cerr << "Error al crear el archivo binario: " << nombreArchivo << endl;
        return;
    }

    size_t cantidadPaquetes = paquetes.size();
    archivo.write(reinterpret_cast<const char*>(&cantidadPaquetes), sizeof(size_t));
    for (const auto& par : paquetes) {
        const Package* pBase = par.second;
        const TwoDayPackage* pTwoDay = dynamic_cast<const TwoDayPackage*>(pBase);
        const OverNightPackage* pOverNight = dynamic_cast<const OverNightPackage*>(pBase);
        int tipo = 0; // 0 = Package, 1 = TwoDayPackage, 2 = OverNightPackage
        if (pTwoDay) tipo = 1;
        else if (pOverNight) tipo = 2;
        archivo.write(reinterpret_cast<const char*>(&tipo), sizeof(int));
        string nombre_s = pBase->getNameRemi();
        string addres_s = pBase->getAddresRemi();
        string city_s = pBase->getCityRemi();
        string state_s = pBase->getStateRemi();
        int ZIP_s = pBase->getZIPRemi();
        string nombre_r = pBase->getNameDesti();
        string addres_r = pBase->getAddresDesti();
        string city_r = pBase->getCityDesti();
        string state_r = pBase->getStateDesti();
        int ZIP_r = pBase->getZIPDesti();
        double weight = pBase->getWeight();
        double cost = pBase->getCost();
        string ID = pBase->getID();
        
        size_t len;
        len = nombre_s.size();
        archivo.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        archivo.write(nombre_s.c_str(), len);
        len = addres_s.size();
        archivo.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        archivo.write(addres_s.c_str(), len);
        len = city_s.size();
        archivo.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        archivo.write(city_s.c_str(), len);
        len = state_s.size();
        archivo.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        archivo.write(state_s.c_str(), len);
        archivo.write(reinterpret_cast<const char*>(&ZIP_s), sizeof(int));
        len = nombre_r.size();
        archivo.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        archivo.write(nombre_r.c_str(), len);
        len = addres_r.size();
        archivo.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        archivo.write(addres_r.c_str(), len);
        len = city_r.size();
        archivo.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        archivo.write(city_r.c_str(), len);
        len = state_r.size();
        archivo.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        archivo.write(state_r.c_str(), len);
        archivo.write(reinterpret_cast<const char*>(&ZIP_r), sizeof(int));
        archivo.write(reinterpret_cast<const char*>(&weight), sizeof(double));
        archivo.write(reinterpret_cast<const char*>(&cost), sizeof(double));
        len = ID.size();
        archivo.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
        archivo.write(ID.c_str(), len);
        if (tipo == 1) {
            double flat_fee = pTwoDay->getFlat_fee();
            archivo.write(reinterpret_cast<const char*>(&flat_fee), sizeof(double));
        } else if (tipo == 2) {
            double additional_fee = pOverNight->getAdditional_fee();
            archivo.write(reinterpret_cast<const char*>(&additional_fee), sizeof(double));
        }
    }
    archivo.close();
    cout << "Datos guardados exitosamente en archivo binario: " << nombreArchivo << endl;
}

void limpiarPaquetes(map<string, Package*>& paquetes) {
    for (auto& par : paquetes) {
        delete par.second;
    }
    paquetes.clear();
}

map<string, Package*> cargarDesdeArchivoBinario(const string& nombreArchivo) {
    map<string, Package*> paquetes;
    ifstream archivo(nombreArchivo, ios::binary | ios::in);
    if (!archivo) {
        cerr << "Error al abrir el archivo binario: " << nombreArchivo << endl;
        return paquetes;
    }
    size_t cantidadPaquetes;
    archivo.read(reinterpret_cast<char*>(&cantidadPaquetes), sizeof(size_t));
    for (size_t i = 0; i < cantidadPaquetes; i++) {
        int tipo;
        archivo.read(reinterpret_cast<char*>(&tipo), sizeof(int));
        string nombre_s, addres_s, city_s, state_s;
        int ZIP_s;
        string nombre_r, addres_r, city_r, state_r;
        int ZIP_r;
        double weight, cost;
        string ID;
        size_t len;
        archivo.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        nombre_s.resize(len);
        archivo.read(&nombre_s[0], len);
        archivo.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        addres_s.resize(len);
        archivo.read(&addres_s[0], len);
        archivo.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        city_s.resize(len);
        archivo.read(&city_s[0], len);
        archivo.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        state_s.resize(len);
        archivo.read(&state_s[0], len);
        archivo.read(reinterpret_cast<char*>(&ZIP_s), sizeof(int));
        archivo.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        nombre_r.resize(len);
        archivo.read(&nombre_r[0], len);
        archivo.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        addres_r.resize(len);
        archivo.read(&addres_r[0], len);
        archivo.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        city_r.resize(len);
        archivo.read(&city_r[0], len);
        archivo.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        state_r.resize(len);
        archivo.read(&state_r[0], len);
        archivo.read(reinterpret_cast<char*>(&ZIP_r), sizeof(int));
        archivo.read(reinterpret_cast<char*>(&weight), sizeof(double));
        archivo.read(reinterpret_cast<char*>(&cost), sizeof(double));
        archivo.read(reinterpret_cast<char*>(&len), sizeof(size_t));
        ID.resize(len);
        archivo.read(&ID[0], len);
        if (tipo == 0) {
            paquetes[ID] = new Package(nombre_s.c_str(), addres_s.c_str(), city_s.c_str(), state_s.c_str(), ZIP_s,
                                       nombre_r.c_str(), addres_r.c_str(), city_r.c_str(), state_r.c_str(), ZIP_r,
                                       weight, cost, ID.c_str());
        } else if (tipo == 1) {
            double flat_fee;
            archivo.read(reinterpret_cast<char*>(&flat_fee), sizeof(double));
            paquetes[ID] = new TwoDayPackage(flat_fee, nombre_s.c_str(), addres_s.c_str(), city_s.c_str(), state_s.c_str(), ZIP_s,
                                             nombre_r.c_str(), addres_r.c_str(), city_r.c_str(), state_r.c_str(), ZIP_r,
                                             weight, cost, ID.c_str());
        } else if (tipo == 2) {
            double additional_fee;
            archivo.read(reinterpret_cast<char*>(&additional_fee), sizeof(double));
            paquetes[ID] = new OverNightPackage(additional_fee, nombre_s.c_str(), addres_s.c_str(), city_s.c_str(), state_s.c_str(), ZIP_s,
                                                nombre_r.c_str(), addres_r.c_str(), city_r.c_str(), state_r.c_str(), ZIP_r,
                                                weight, cost, ID.c_str());
        }
    }
    archivo.close();
    cout << "Datos cargados exitosamente desde archivo binario: " << nombreArchivo << endl;
    return paquetes;
}

void ordenTipoPaquete(map<string, Package*>& paquetes){
    vector<Package*> standard;
    vector<Package*> twoday;
    vector<Package*> overnight;
    
    for (map<string, Package*>::iterator it = paquetes.begin(); it != paquetes.end(); ++it) {
        Package* paquete = it->second;
        const char* tipo = paquete->getTipo();
        if (strcmp(tipo, "Standard") == 0) {
            standard.push_back(paquete);
        } else if (strcmp(tipo, "TwoDay") == 0) {
            twoday.push_back(paquete);
        } else if (strcmp(tipo, "OverNight") == 0) {
            overnight.push_back(paquete);
        }
    }

    cout << "======== Paquetes Standard ========" << endl;
    for (Package* p : standard) {
        cout << *p << endl;
    }

    cout << "======== Paquetes TwoDay ========" << endl;
    for (Package* p : twoday) {
        cout << *p << endl;
    }

    cout << "======== Paquetes OverNight ========" << endl;
    for (Package* p : overnight) {
        cout << *p << endl;
    }

}

bool compararPorCosto(Package* a, Package* b) {
    return a->CalculateCost() < b->CalculateCost();
}

void ordenCostoEnvio(map<string, Package*>& paquetesM){
    vector<Package*> paquetesV;
    for (auto& par : paquetesM) {
        paquetesV.push_back(par.second);
    }
    
    sort(paquetesV.begin(), paquetesV.end(), compararPorCosto);
    
    cout << "Paquetes ordenados por costo de envío:\n";
    for (Package* p : paquetesV) {
        cout << *p;
    }
}

void extraerModificar(map<string, Package*>& paquetes) {
    // Ids de los 15 ejemplos 
    const string idStandard  = "N001";
    const string idTwoDay    = "T001";
    const string idOverNight = "O001";

    double nuevoPeso, nuevoCosto;

    // Package
    if (paquetes.count(idStandard)) {
        cout << "Modificando paquete STANDARD (ID: " << idStandard << ")\n";
        cout << "  Nuevo peso: ";
        cin  >> nuevoPeso;
        cout << "  Nuevo costo por unidad: ";
        cin  >> nuevoCosto;
        paquetes[idStandard]->setWeight(nuevoPeso);
        paquetes[idStandard]->setCost(nuevoCosto);
        cout << "  → Nuevo estado:\n" << *paquetes[idStandard] << "\n";
    } else {
        cout << "No existe paquete Standard con ID " << idStandard << "\n";
    }

    // Two day
    if (paquetes.count(idTwoDay)) {
        cout << "Modificando paquete TWODAY (ID: " << idTwoDay << ")\n";
        cout << "  Nuevo peso: ";
        cin  >> nuevoPeso;
        cout << "  Nuevo costo por unidad: ";
        cin  >> nuevoCosto;
        paquetes[idTwoDay]->setWeight(nuevoPeso);
        paquetes[idTwoDay]->setCost(nuevoCosto);
        cout << "  → Nuevo estado:\n" << *paquetes[idTwoDay] << "\n";
    } else {
        cout << "No existe paquete TwoDay con ID " << idTwoDay << "\n";
    }

    // Over Night
    if (paquetes.count(idOverNight)) {
        cout << "Modificando paquete OVERNIGHT (ID: " << idOverNight << ")\n";
        cout << "  Nuevo peso: ";
        cin  >> nuevoPeso;
        cout << "  Nuevo costo por unidad: ";
        cin  >> nuevoCosto;
        paquetes[idOverNight]->setWeight(nuevoPeso);
        paquetes[idOverNight]->setCost(nuevoCosto);
        cout << "  → Nuevo estado:\n" << *paquetes[idOverNight] << "\n";
    } else {
        cout << "No existe paquete OverNight con ID " << idOverNight << "\n";
    }
}
