#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
class Producto {
    private:
        string codigo;
        string nombre;
        double precio;
        int cantidad;
        // Constructor
    public:
        Producto(string cod, string nom, double pre, int cant) {
            codigo = cod;
            nombre = nom;
            precio = pre;
            cantidad = cant;
        };
        // Getters
        string getCodigo() {
            return codigo;
        }
        string getNombre() {
            return nombre;
        }
        double getPrecio() {
            return precio;
        }
        int getCantidad() {
            return cantidad;
        }
        // Setters
        void setCodigo(string cod) {
            codigo = cod;  
        }   
        void setNombre(string nom) {
            nombre = nom;
        }
        void setPrecio(double pre) {
            if (pre < 0) {
                cout << " ERROR: El precio no puede ser negativo. Estableciendo a 0." << endl;
                precio = 0.0;
            } else {
                precio = pre;
            }
        }
        void setCantidad(int cant) {
            cantidad = cant;
        }
        void aplicarDescuento(double porcentaje) {
            if (porcentaje < 0 || porcentaje > 100) {
                cout << " ERROR: Porcentaje de descuento inválido (debe ser entre 0 y 100)." << endl;
                return;
            }
            double montoDescuento = precio * (porcentaje / 100);
            precio = precio - montoDescuento;
            
        }   
        // Metodos
        double calcularValorTotal() {
            return precio * cantidad;
        }
        
        void mostrarInfo() {
            cout << "Código: " << getCodigo() << endl;
            cout << "Nombre: " << getNombre() << endl;
            cout << "Precio: " <<fixed<< setprecision(2) << getPrecio() << endl;
            cout << "Cantidad: " << getCantidad() << endl;
            cout << "Valor total: " <<fixed<< setprecision(2) << calcularValorTotal() << endl;
        }
};

int main() {
    //variables para el producto
    string cod, nom;
    double pre;
    int cant;
    int porcentaje;
    //pedirle los datos al usuario
    cout << "Código del producto: ";
    getline(cin, cod);
    cout << "Nombre del producto: ";
    getline(cin, nom);
    cout << "Precio del producto: ";
    cin >> pre;
    cout << "Cantidad del producto: ";
    cin >> cant;
    cout<<"Ingrese el porcentaje del descuento: ";
    cin >> porcentaje;
    cin.ignore();
    //validar setters
    // Crear objetos con los datos ingresados
    Producto producto1(cod, nom, pre, cant);
    producto1.aplicarDescuento(porcentaje);
    producto1.calcularValorTotal();
    producto1.mostrarInfo();
    return 0;
}              