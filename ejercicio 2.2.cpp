#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>
using namespace std;

// Función para limpiar el buffer de entrada despues de leer numeros para no escribir a toda hora cin.ignore(numeric_limits<streamsize>::max(), '\n');
void limpiarBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// clase padre, empleado
class Empleado {
private:
    string nombreCompleto;
    string numeroEmpleado;
    double salarioBase;

public:
    // Constructor
    Empleado(string nombre, string numero, double salario)
        : nombreCompleto(nombre), numeroEmpleado(numero), salarioBase(salario) {}

    // Getters
    string getNombre() const { return nombreCompleto; }
    string getNumeroEmpleado() const { return numeroEmpleado; }
    double getSalarioBase() const { return salarioBase; }

    // Setters con validación
    void setNombre(const string& nombre) {
       nombreCompleto = nombre;
    }
    
    void setNumeroEmpleado(const string& numero) {
      numeroEmpleado = numero;
    }
    
    void setSalarioBase(double salario) {
        salarioBase = salario;
    }

    //metodo virtual, mostar informacion
    virtual void mostrarInfo() const {
        cout << "Nombre: " << getNombre() << endl;
        cout << "Identificacion: " << getNumeroEmpleado() << endl;
    }
    
    // Metodo virtual, calcular salario total
    virtual double calcularSalarioTotal() const = 0;

    // Destructor virtual
    virtual ~Empleado() {}
};

// Clase derivada empleado de tiempo completo

class EmpleadoTiempoCompleto : public Empleado {
private:
    string beneficios;
    double bono;

public:
    // Constructor
    EmpleadoTiempoCompleto(string nombre, string numero, double salario, string benef, double bon)
        : Empleado(nombre, numero, salario), beneficios(benef), bono(bon) {}

    // Getters y Setters...
    string getBeneficios() const { return beneficios; }
    double getBono() const { return bono; }

    void setBeneficios(const string& benef) { beneficios = benef; }
    void setBono(double bon) {
        if (bon < 0) {
            cout << "El bono no puede ser negativo" << endl;
        } else {
            bono = bon;
        }
    }

    // Calculo del salario: Base + Bono
    double calcularSalarioTotal() const override {
        return getSalarioBase() + bono;
    }

    //mostrar informacion
    void mostrarInfo() const override {
        cout << "//// Empleado a Tiempo Completo ////" << endl;
        Empleado::mostrarInfo();
        cout << "Salario Base: $" << getSalarioBase() << endl;
        cout << "Bono: $" << bono << endl;
        cout << "Beneficios: " << beneficios << endl;
    }
};
// clase derivada EmpleadoPorHoras
class EmpleadoPorHoras : public Empleado {
private:
    int horasTrabajadas;
    double tarifaPorHora;

public:
    // Constructor
    EmpleadoPorHoras(string nombre, string numero, double salario, int horas, double tarifa)
        : Empleado(nombre, numero, salario), horasTrabajadas(horas), tarifaPorHora(tarifa) {}

    // Getters y Setters...
    int getHorasTrabajadas() const { return horasTrabajadas; }
    double getTarifaPorHora() const { return tarifaPorHora; }

    void setHorasTrabajadas(int horas) {
        horasTrabajadas = horas;
    }

    void setTarifaPorHora(double tarifa) {
        if (tarifa <= 0) {
            cout << "debe de ser positivo" << endl;
        } else {
            tarifaPorHora = tarifa;
        }
    }

    // Cálculo del salario: Horas * Tarifa
    double calcularSalarioTotal() const override {
        return (double)horasTrabajadas * tarifaPorHora;
    }

    // metodo virtual, mostar informacion
    void mostrarInfo() const override {
        cout << "--- Empleado por Horas ---" << endl;
        Empleado::mostrarInfo(); 
        cout << "Horas Trabajadas: " << horasTrabajadas << endl;
        cout << "Tarifa por Hora: $" << tarifaPorHora << endl;
    }
};
// FUNCIÓN PRINCIPAL perras

int main() {
    cout << "===== SISTEMA DE EMPLEADOS C++ =====" << endl;

    // variables para empleados a tiempo completo
    string nombre1, numEmp1, benef1;
    double salario1, bono1;

    cout << "\nDatos Empleado a Tiempo Completo " << endl;
    cout << "Nombre Completo: ";
    getline(cin, nombre1);
    cout << "Número de Empleado: ";
    getline(cin, numEmp1);
    cout << "Salario Base: $";
    cin >> salario1;
    cout << "Monto del Bono: $";
    cin >> bono1;
    limpiarBuffer();
    cout << "Beneficios: ";
    getline(cin, benef1);

    // Entrada para Empleado por Horas 
    string nombre2, numEmp2;
    int horas2;
    double tarifa2;

    cout << "\nDatos Empleado por Horas" << endl;
    cout << "Nombre Completo: ";
    getline(cin, nombre2);
    cout << "Número de Empleado: ";
    getline(cin, numEmp2);
    cout << "Horas Trabajadas: ";
    cin >> horas2;
    cout << "Tarifa por Hora: $";
    cin >> tarifa2;
    limpiarBuffer(); 

    // Creación de objetos
    EmpleadoTiempoCompleto emp1(nombre1, numEmp1, salario1, benef1, bono1);
    EmpleadoPorHoras emp2(nombre2, numEmp2, 0, horas2, tarifa2);

    cout << "\n" << string(50, '=') << endl;
    cout << "resultados iniciales" << endl;
    cout << string(50, '=') << "\n" << endl;

    emp1.mostrarInfo();
    cout << ">> Salario Total: $" << emp1.calcularSalarioTotal() << endl;
    cout << endl;

    emp2.mostrarInfo();
    cout << ">> Salario Total: $" << emp2.calcularSalarioTotal() << endl;

    //PRUEBA DE SETTERS
    cout << "\n--- PRUEBA DE SETTERS (Cambios) ---" << endl;

    emp1.setSalarioBase(emp1.getSalarioBase() + 100);
    emp2.setHorasTrabajadas(emp2.getHorasTrabajadas() + 5);

    cout << "\n" << string(50, '=') << endl;
    cout << "           RESULTADOS TRAS CAMBIOS" << endl;
    cout << string(50, '=') << "\n" << endl;

    emp1.mostrarInfo();
    cout << ">> Nuevo Salario Total: $" << emp1.calcularSalarioTotal() << endl;
    cout << endl;

    emp2.mostrarInfo();
    cout << ">> Nuevo Salario Total: $" << emp2.calcularSalarioTotal() << endl;

    return 0;
}