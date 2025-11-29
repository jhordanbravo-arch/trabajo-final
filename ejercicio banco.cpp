#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>
#include <iomanip> // Para formatear la salida de saldo

using namespace std;

// Funcion auxiliar para limpiar el buffer de entrada
void limpiarBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// =========================================================================
// CLASE BASE: Cuenta
// =========================================================================
class Cuenta {
private:
    string numeroCuenta;
    string propietario;
    double saldo;

public:
    // Constructor
    Cuenta(string num, string prop, double sal) : 
        numeroCuenta(num), propietario(prop), saldo(sal) {
        // Asegurar que el saldo inicial no sea negativo
        if (saldo < 0) saldo = 0; 
    }

    // --- Getters ---
    string getNumeroCuenta() const { return numeroCuenta; }
    string getPropietario() const { return propietario; }
    double getSaldo() const { return saldo; }

    // --- Setters con validaciones ---
    void setNumeroCuenta(const string& num) {
        if (num.empty()) {
            cout << " ERROR: El numero de cuenta no puede estar vacio." << endl;
        } else {
            numeroCuenta = num;
        }
    }
    
    void setPropietario(const string& prop) {
        if (prop.empty()) {
            cout << " ERROR: El nombre del propietario no puede estar vacio." << endl;
        } else {
            propietario = prop;
        }
    }
    
    void setSaldo(double sal) {
        if (sal < 0) {
            cout << " ERROR: El saldo no puede ser negativo. Se mantiene el valor anterior." << endl;
        } else {
            saldo = sal;
        }
    }

    // --- Metodos Virtuales ---
    virtual void depositar(double monto) {
        if (monto > 0) {
            saldo += monto;
            cout << " Deposito exitoso. Saldo actual: $" << fixed << setprecision(2) << saldo << endl;
        } else {
            cout << " ERROR: El monto a depositar debe ser positivo." << endl;
        }
    }

    virtual void retirar(double monto) {
        if (monto > 0 && monto <= saldo) {
            saldo -= monto;
            cout << " Retiro exitoso. Saldo actual: $" << fixed << setprecision(2) << saldo << endl;
        } else if (monto <= 0) {
            cout << " ERROR: El monto a retirar debe ser positivo." << endl;
        } else {
            cout << " ERROR: Saldo insuficiente para el retiro." << endl;
        }
    }

    virtual void mostrarInfo() const {
        cout << "\n--- DATOS DE LA CUENTA ---" << endl;
        cout << " Numero: " << numeroCuenta << endl;
        cout << " Propietario: " << propietario << endl;
        cout << " Saldo: $" << fixed << setprecision(2) << saldo << endl;
    }
    
    // Destructor virtual
    virtual ~Cuenta() {}
};

// =========================================================================
// CLASE DERIVADA: CuentaAhorro
// =========================================================================
class CuentaAhorro : public Cuenta {
private:
    double tasaInteres;

public:
    // Constructor
    CuentaAhorro(string num, string prop, double sal, double tasa)
        : Cuenta(num, prop, sal), tasaInteres(tasa) {
        if (tasa < 0) tasaInteres = 0;
    }

    // Getter y Setter
    double getTasaInteres() const { return tasaInteres; }
    void setTasaInteres(double tasa) {
        if (tasa >= 0) {
            tasaInteres = tasa;
        } else {
            cout << " ERROR: La tasa de interes no puede ser negativa." << endl;
        }
    }

    // Metodo propio
    void generarInteres() {
        double interesGenerado = getSaldo() * tasaInteres;
        if (interesGenerado > 0) {
            setSaldo(getSaldo() + interesGenerado);
            cout << " Interes generado (" << tasaInteres * 100 << "%): $" << fixed << setprecision(2) << interesGenerado << endl;
        } else {
             cout << " No se genero interes (Saldo cero o tasa cero)." << endl;
        }
    }

    // Sobrescritura (Usa la logica de la clase base)
    void depositar(double monto) override {
        cout << "[CuentaAhorro] ";
        Cuenta::depositar(monto);
    }
    
    // Sobrescritura (Usa la logica de la clase base)
    void retirar(double monto) override {
        cout << "[CuentaAhorro] ";
        Cuenta::retirar(monto);
    }

    void mostrarInfo() const override {
        Cuenta::mostrarInfo();
        cout << " Tipo: Ahorro" << endl;
        cout << " Tasa Interes: " << fixed << setprecision(4) << tasaInteres << endl;
    }
};

// =========================================================================
// CLASE DERIVADA: CuentaCorriente
// =========================================================================
class CuentaCorriente : public Cuenta {
private:
    double limiteDescubierto;

public:
    // Constructor
    CuentaCorriente(string num, string prop, double sal, double limite)
        : Cuenta(num, prop, sal), limiteDescubierto(limite) {
        if (limite < 0) limiteDescubierto = 0;
    }

    // Getter y Setter
    double getLimiteDescubierto() const { return limiteDescubierto; }
    void setLimiteDescubierto(double limite) {
        if (limite >= 0) {
            limiteDescubierto = limite;
        } else {
            cout << " ERROR: El limite descubierto no puede ser negativo." << endl;
        }
    }

    // Metodo propio
    void solicitarDescubierto(double monto) {
        if (monto > 0 && monto <= limiteDescubierto) {
            cout << " Se aprobo descubierto por $" << fixed << setprecision(2) << monto << endl;
            // Despues de solicitarlo, el saldo disponible es (Saldo + Limite)
        } else if (monto <= 0) {
            cout << " ERROR: El monto debe ser positivo." << endl;
        } else {
            cout << " ERROR: El monto excede el limite descubierto de $" << fixed << setprecision(2) << limiteDescubierto << endl;
        }
    }

    // Sobrescritura de retirar (Permite usar el descubierto)
    void retirar(double monto) override {
        if (monto <= 0) {
            cout << " ERROR: El monto a retirar debe ser positivo." << endl;
            return;
        }
        
        // Saldo disponible (saldo actual + limite de descubierto)
        double saldoDisponible = getSaldo() + limiteDescubierto;

        if (monto <= saldoDisponible) {
            double nuevoSaldo = getSaldo() - monto;
            setSaldo(nuevoSaldo); // Usa el setter base que permite saldos negativos

            if (nuevoSaldo < 0) {
                cout << " Retiro exitoso. Se uso el descubierto. Saldo actual: $" << fixed << setprecision(2) << nuevoSaldo << endl;
            } else {
                cout << " Retiro exitoso. Saldo actual: $" << fixed << setprecision(2) << nuevoSaldo << endl;
            }
        } else {
            cout << " ERROR: Monto excede el saldo disponible (Saldo + Limite Descubierto)." << endl;
        }
    }
    
    // Sobrescritura de depositar
    void depositar(double monto) override {
        cout << "[CuentaCorriente] ";
        Cuenta::depositar(monto);
    }
    
    void mostrarInfo() const override {
        Cuenta::mostrarInfo();
        cout << " Tipo: Corriente" << endl;
        cout << " Limite Descubierto: $" << fixed << setprecision(2) << limiteDescubierto << endl;
    }
};

// =========================================================================
// FUNCION PRINCIPAL (main)
// =========================================================================
int main() {
    cout << "===== SISTEMA BANCARIO C++ =====" << endl;

    // --- ENTRADA DE DATOS: Cuenta Ahorro ---
    string numA, propA;
    double salA, tasaA;
    cout << "\n--- DATOS CUENTA AHORRO ---" << endl;
    cout << "Numero de Cuenta: "; getline(cin, numA);
    cout << "Propietario: "; getline(cin, propA);
    cout << "Saldo Inicial: $"; cin >> salA;
    cout << "Tasa de Interes (Ej: 0.02 para 2%%): "; cin >> tasaA;
    limpiarBuffer();

    // --- ENTRADA DE DATOS: Cuenta Corriente ---
    string numC, propC;
    double salC, limC;
    cout << "\n--- DATOS CUENTA CORRIENTE ---" << endl;
    cout << "Numero de Cuenta: "; getline(cin, numC);
    cout << "Propietario: "; getline(cin, propC);
    cout << "Saldo Inicial: $"; cin >> salC;
    cout << "Limite Descubierto: $"; cin >> limC;
    limpiarBuffer();

    // =========================================================================
    // EJEMPLO DE USO (Basado en el enunciado)
    // =========================================================================
    
    // Creacion de objetos con los datos ingresados
    CuentaAhorro ahorros(numA, propA, salA, tasaA);
    CuentaCorriente corriente(numC, propC, salC, limC);

    cout << "\n" << string(50, '=') << endl;
    cout << "           TRANSACCIONES DE AHORRO" << endl;
    cout << string(50, '=') << endl;

    // Ahorro
    cout << "\n[AHORRO]: Deposito de $1000.00" << endl;
    ahorros.depositar(1000.00);
    ahorros.mostrarInfo();
    
    cout << "\n[AHORRO]: Generando intereses..." << endl;
    ahorros.generarInteres();
    ahorros.mostrarInfo();

    cout << "\n" << string(50, '=') << endl;
    cout << "           TRANSACCIONES CORRIENTES" << endl;
    cout << string(50, '=') << endl;

    // Corriente
    cout << "\n[CORRIENTE]: Retiro de $2500.00 (Usando descubierto si es necesario)" << endl;
    corriente.retirar(2500.00); 
    corriente.mostrarInfo();
    
    cout << "\n[CORRIENTE]: Solicitando descubierto de $500.00" << endl;
    corriente.solicitarDescubierto(500.00);

    return 0;
}