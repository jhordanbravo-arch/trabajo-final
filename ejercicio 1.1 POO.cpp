#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
// Cllase vehículo base 
class Vehículo {
    private:
        string marca;
        string modelo;
        int ano;
        double velocidadMaxima;
        // Constructor  para la clase de vehiculos, que inicializa todos los atributos
    public:
        Vehículo(string marc, string model, int an, double velocidadMaxim) {
            marca = marc;
            modelo = model;
            ano = an;
            velocidadMaxima = velocidadMaxim;
        };
        // Getters para los atributos
        string getMarca() {
            return marca;
        }
        string getModelo() {
            return modelo;
        }
        int getAño() {
            return ano;
        }
        double getVelocidadMaxima() {
            return velocidadMaxima;
        }
        // Setters para los atributos
        void setMarca(string marc) {
            marca = marc;
        }
        void setModelo(string model) {
            modelo = model;
        }
        void setAno(int an) {
            // Validar que el año sea mayor a 1886
            if (an < 1886) {
                cout << " ERROR: El año debe ser mayor a 1886. Se usará un valor por defecto (1886)." << endl;
                ano = 1886; // Asignar un valor seguro por defecto
            } else {
                ano = an;
            }
        };
        void setVelocidadMaxima(double velocidadMaxim) {
            // Validar que la velocidad maxima sea positiva
            if (velocidadMaxim > 0) {
                velocidadMaxima = velocidadMaxim;
            } else {
                cout << " ERROR: La velocidad maxima debe ser positiva. Se usará un valor por defecto (10.0)." << endl;
                velocidadMaxima = 10.0; // Asignar un valor seguro por defecto
            }
        };
        
        //Metodo para mostar la informacion del vehiculo
        void mostrarInfo() {
            cout << "Marca: " << getMarca() << endl;
            cout << "Modelo: " << getModelo() << endl;
            cout << "Año: " << getAño() << endl;
            cout << "Velocidad máxima: " << getVelocidadMaxima() << endl;
        }
        };
    

int main() {
    // Variables para el vehiculo
    string mar, mode;
    int a; 
    double vmax;
    //pedirle los datos al usuario
    cout << "Marca del vehículo: ";
    getline(cin, mar);
    cout << "Modelo del vehículo: ";
    getline(cin, mode);
    cout << "Año del vehículo: ";
    cin >> a;
    cout << "Velocidad máxima del vehículo: ";
    cin >> vmax;
    cin.ignore();
    // Crear objetos con los datos ingresados
    Vehículo vehi1(mar, mode, a, vmax);
    //validar los setters por si se ingresa una velocidad negativa o un año menor a 1886
    vehi1.setAno(a); 
    vehi1.setVelocidadMaxima(vmax);
    cout << "\n\n";
    vehi1.mostrarInfo();
    return 0;
}