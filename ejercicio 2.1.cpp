#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;
// Clase base de Vehículo
class Vehiculo {
    private:
        string marca;
        string modelo;
        int ano;
        double velocidadMaxima;
        // Constructor  para la clase de vehiculos, que inicializa todos los atributos
    public:
        Vehiculo(string marc, string model, int an, double velocidadMaxim) {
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
        virtual void mostrarInfo() {
            cout << "Marca: " << getMarca() << endl;
            cout << "Modelo: " << getModelo() << endl;
            cout << "Año: " << getAño() << endl;
            cout << "Velocidad máxima: " << getVelocidadMaxima() << endl;
        };
         // Destructor virtual
         virtual ~Vehiculo() {}
        };
        //clase derivada
        class autito : public Vehiculo {
            private:
            int numeroPuertas;
            string tipoCombustible;
            // Constructor
            public:
            autito(string marc, string model, int an, double velocidadMaxim, int numPu, string combustible) 
            : Vehiculo(marc, model, an, velocidadMaxim) {
                numeroPuertas = numPu;
                tipoCombustible = combustible;
            };
            // Getters adicionales
            int getNumeroPuertas() {
                return numeroPuertas;
            }
            string getTipoCombustible() {
                return tipoCombustible;
            }
            // Setters adicionales
            void setNumeroPuertas(int numPu) {
                if (numPu < 0)
                {
                    cout << " ERROR: El numero de puertas no puede ser negativo. Se usará un valor por defecto (0)." << endl;
                    numeroPuertas = 1; // Se asignará un valor seguro por defecto
                }else
                {
                    numeroPuertas = numPu;
                }
                
            }
            void setTipoCombustible(string combustible) {
                tipoCombustible = combustible;
            };
            //Sobre escribir la funcion con override, metodo mostrar info
           void mostrarInfo() override {
            cout << "\n--- Información del Auto Particular ---" << endl;
            Vehiculo::mostrarInfo(); // Llama a la función de la clase base
            cout << "Numero de puertas: " << getNumeroPuertas() << endl;
            cout << "Tipo de combustible: " << getTipoCombustible() << endl;
            cout << "---------------------------------------" << endl;
        };
        
        // Destructor
        virtual ~autito() {}

    };
    class motocicleta : public Vehiculo {
        private:
        bool tieneAlarón;
        int cilindrada;
        // Constructor
        public:
        motocicleta(string marc, string model, int an, double velocidadMaxim, bool aleron, int cc) 
        : Vehiculo(marc, model, an, velocidadMaxim) {
            tieneAlarón = aleron;
            cilindrada = cc;
        };
        //getters adicionales
        bool getTieneAlarón() {
            return tieneAlarón;
        }
        int getCilindrada() {
            return cilindrada;
        }
        void mostrarInfo() override {
            cout << "\n--- Información del Motocicleta Particular ---" << endl;
            Vehiculo::mostrarInfo(); // Llama a la función de la clase base
            cout << "Tiene alaron: " << getTieneAlarón() << endl;
            cout << "Cilindrada: " << getCilindrada() << endl;
            cout << "---------------------------------------" << endl;
        };
        // Destructor
        ~motocicleta() override {}
    };
    //funcion principla

int main() {
    cout << "========== EJEMPLO DE HERENCIA EN C++ ==========" << endl << endl;
    // Variables para el autito
    string modeauto;
    string b;
    int aauto;
    double vmaxauto;
    string combustibleauto;
    int numPuertasauto;

    //pedirle los datos al usuario
    cout << "\n";
    cout<<"Ingrese los datos del automovil\n";
    cout << "Marca del automovil: ";
    getline(cin, b);
    cout << "Modelo del automovil: ";
    getline(cin, modeauto);
    cout << "Ano del automovil: ";
    cin >> aauto;
    cout << "Velocidad máxima del automovil: ";
    cin >> vmaxauto;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Tipo de combustible del automovil: ";
    getline(cin, combustibleauto);
    cout << "Numero de puertas del automovil: ";
    cin >> numPuertasauto;
    cin.ignore();
    //variables para la motocicleta
    string marmoto, modelmoto;
    int amoto;
    double vmaxmoto;
    bool aleronato;
    int cciato;
    //pedirle los datos al usuario

    cout << "\n\n";
    cout<<"Ingrese los datos del motocicleta\n ";
    cout << "Marca del motocicleta: ";
    getline(cin, marmoto);
    cout << "Modelo del motocicleta: ";
    getline(cin, modelmoto);
    cout << "Ano del motocicleta: ";
    cin >> amoto;
    cout << "Velocidad maxima del motocicleta: ";
    cin >> vmaxmoto;
    cout << "Tiene aleron del motocicleta: ";
    cin >> aleronato;
    cout << "Cilindrada del motocicleta: \n";
    cin >> cciato;
    // Crear objetos para la clase autito

    autito autito1(b, modeauto, aauto, vmaxauto, numPuertasauto, combustibleauto);
    //validar setters

    autito1.setAno(aauto);
    autito1.setVelocidadMaxima(vmaxauto);
    autito1.setNumeroPuertas(numPuertasauto);
    autito1.mostrarInfo();
    cout << "\n\n";
    cin.ignore();
    motocicleta motocicleta1(marmoto, modelmoto, amoto, vmaxmoto, aleronato, cciato);
    //valiodar setters para la motocicleta

    motocicleta1.setAno(amoto);
    motocicleta1.setVelocidadMaxima(vmaxmoto);
    motocicleta1.mostrarInfo();
    
    


    return 0;
}