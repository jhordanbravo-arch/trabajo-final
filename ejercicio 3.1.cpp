#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>

using namespace std;

// Funcion para limpiar el buffer de entrada despues de leer numeros
void limpiarBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// clase abuelo, animal
class Animal {
private:
    string nombreAnimal; // Nombre del animal
    int edadAnimal;      // Edad en anios
    double pesoAnimal;   // Peso en kilogramos

public:
    // Constructor
    Animal(string nom, int ed, double pes)
        : nombreAnimal(nom), edadAnimal(ed), pesoAnimal(pes) {}

    //Getters
    string getNombre() const { 
        return nombreAnimal; 
    }
    int getEdad() const { 
        return edadAnimal; 
    }
    double getPeso() const {
         return pesoAnimal; 
        }

    // Setters con validacion
    void setNombre(const string& nuevoNombre) {
       nombreAnimal = nuevoNombre;
    }
    
    void setEdad(int nuevaEdad) {
      edadAnimal = nuevaEdad;
    }
    
    void setPeso(double nuevoPeso) {
      pesoAnimal = nuevoPeso;
    }

    //Metodos Virtuales
    virtual void mostrarInfo() const {
        cout << "  Nombre: " << getNombre() << endl;
        cout << "  Edad: " << getEdad() << " anios" << endl;
        cout << "  Peso: " << getPeso() << " kg" << endl;
    }

    virtual void hacerSonido() const = 0;

    // Destructor virtual
    virtual ~Animal() {}
};


// clase padre, mamifero

class Mamifero : public Animal {
private:
    bool colaMamifero; // True si tiene cola
    
public:
    // Constructor
    Mamifero(string nom, int ed, double pes, bool tieneCola)
        : Animal(nom, ed, pes), colaMamifero(tieneCola) {}

    // Getter y Setter
    bool getTieneCola() const { return colaMamifero; }
    void setTieneCola(bool cola) { colaMamifero = cola; }

    // Sobrescritura con override de mostrarInfo
    void mostrarInfo() const override {
        Animal::mostrarInfo();
        cout << "  Tiene Cola: " << (colaMamifero ? "Si" : "No") << endl;
    }
};

// clase hija, ave

class Ave : public Animal {
private:
    double envergadura; // Envergadura de las alas en metros
    
public:
    // Constructor
    Ave(string nom, int ed, double pes, double enverg)
        : Animal(nom, ed, pes), envergadura(enverg) {}

    // Getter y Setter
    double getEnvergadura() const { return envergadura; }
    void setEnvergadura(double env) {
        if (env < 0) {
            cout << " ERROR: Envergadura no puede ser negativa." << endl;
        } else {
            envergadura = env;
        }
    }

    // Sobrescritura de mostrarInfo
    void mostrarInfo() const override {
        Animal::mostrarInfo();
        cout << "  Envergadura: " << envergadura << " m" << endl;
    }
};


// CLASES DERIVADAS CONCRETAS (Mamiferos)

class Perro : public Mamifero {
private:
    string razaPerruna;
public:
    // Constructor
    Perro(string nom, int ed, double pes, bool cola, string raza)
        : Mamifero(nom, ed, pes, cola), razaPerruna(raza) {}

    // Getter y Setter
    string getRaza() const { return razaPerruna; }
    void setRaza(const string& raz) { razaPerruna = raz; }

    void hacerSonido() const override {
        cout << getNombre() << " dice: guaf guaf" << endl;
    }

    void mostrarInfo() const override {
        cout << "\n--- PERRO ---" << endl;
        Mamifero::mostrarInfo();
        cout << "  Raza: " << razaPerruna << endl;
    }
};

class Gato : public Mamifero {
private:
    string colorPelaje;
public:
    // Constructor
    Gato(string nom, int ed, double pes, bool cola, string color)
        : Mamifero(nom, ed, pes, cola), colorPelaje(color) {}

    // Getter y Setter
    string getColorPelaje() const { return colorPelaje; }
    void setColorPelaje(const string& color) { colorPelaje = color; }

    void hacerSonido() const override {
        cout << getNombre() << " dice: grrrrr miau miaaaaaaau" << endl;
    }

    void mostrarInfo() const override {
        cout << "\n--- GATO ---" << endl;
        Mamifero::mostrarInfo();
        cout << "  Color de Pelaje: " << colorPelaje << endl;
    }
};

// CLASES DERIVADAS CONCRETAS (Aves)

class Loro : public Ave {
private:
    bool puedeHablar;
public:
    // Constructor
    Loro(string nom, int ed, double pes, double enverg, bool habla)
        : Ave(nom, ed, pes, enverg), puedeHablar(habla) {}

    // Getter y Setter
    bool getPuedeHablar() const { return puedeHablar; }
    void setPuedeHablar(bool habla) { puedeHablar = habla; }

    void hacerSonido() const override {
        cout << getNombre() << " dice: ";
        if (puedeHablar) {
            cout << "krii que puto trabajo para sacarme canas" << endl;
        } else {
            cout << "kriii " << endl;
        }
    }

    void mostrarInfo() const override {
        cout << "\n--- LORO ---" << endl;
        Ave::mostrarInfo();
        cout << "  Puede Hablar: " << (puedeHablar ? "Si" : "No") << endl;
    }
};

class Aguila : public Ave {
private:
    double agudezaVisual; // En escala de 0 a 10, 0 si es ciega y 10 si puede ver que este trabajo me dara un 5.0
public:
    // Constructor
    Aguila(string nom, int ed, double pes, double enverg, double visual)
        : Ave(nom, ed, pes, enverg), agudezaVisual(visual) {}

    // Getter y Setter
    double getAgudezaVisual() const { return agudezaVisual; }
    void setAgudezaVisual(double visual) { 
        if (visual < 0 || visual > 10) {
            cout << " ERROR: Agudeza visual fuera de rango (0-10)." << endl;
        } else {
            agudezaVisual = visual;
        }
    }

    void hacerSonido() const override {
        cout << getNombre() << " dice: ¡Chillido agudo!" << endl;
    }

    void mostrarInfo() const override {
        cout << "\n--- AGUILA ---" << endl;
        Ave::mostrarInfo();
        cout << "  Agudeza Visual: " << agudezaVisual << "/10" << endl;
    }
};


// funcion principal
int main() {
    cout << "===== EJEMPLO DE JERARQUIA ANIMAL C++ =====" << endl;

    // --- ENTRADA DE DATOS ---

    // 1. Perro
    string nombreP, razaP; int edadP; double pesoP; char tieneColaP;
    cout << "\n--- Perro ---" << endl;
    cout << "Nombre: "; getline(cin, nombreP);
    cout << "Edad (anios): "; cin >> edadP;
    cout << "Peso (kg): "; cin >> pesoP;
    cout << "¿Tiene cola? (S/N): "; cin >> tieneColaP;
    limpiarBuffer();
    cout << "Raza: "; getline(cin, razaP);

    // 2. Gato
    string nombreG, colorG; int edadG; double pesoG; char tieneColaG;
    cout << "\n--- Gato ---" << endl;
    cout << "Nombre: "; getline(cin, nombreG);
    cout << "Edad (anios): "; cin >> edadG;
    cout << "Peso (kg): "; cin >> pesoG;
    cout << "¿Tiene cola? (S/N): "; cin >> tieneColaG;
    limpiarBuffer();
    cout << "Color de Pelaje: "; getline(cin, colorG);

    // 3. Loro
    string nombreL; int edadL; double pesoL, envergaduraL; char puedeHablarL;
    cout << "\n--- Loro ---" << endl;
    cout << "Nombre: "; getline(cin, nombreL);
    cout << "Edad (anios): "; cin >> edadL;
    cout << "Peso (kg): "; cin >> pesoL;
    cout << "Envergadura alas (m): "; cin >> envergaduraL;
    cout << "¿Puede hablar? (S/N): "; cin >> puedeHablarL;
    limpiarBuffer();

    // 4. Aguila
    string nombreA; int edadA; double pesoA, envergaduraA, agudezaA;
    cout << "\n--- Aguila ---" << endl;
    cout << "Nombre: "; getline(cin, nombreA);
    cout << "Edad (anios): "; cin >> edadA;
    cout << "Peso (kg): "; cin >> pesoA;
    cout << "Envergadura alas (m): "; cin >> envergaduraA;
    cout << "Agudeza Visual (0-10): "; cin >> agudezaA;
    limpiarBuffer();

   
    // creacion de objetos
    
    // Conversion de char a bool
    bool colaP = (tieneColaP == 'S' || tieneColaP == 's');
    bool colaG = (tieneColaG == 'S' || tieneColaG == 's');
    bool hablaL = (puedeHablarL == 'S' || puedeHablarL == 's');
    
    // Creacion de instancias
    Perro miPerro(nombreP, edadP, pesoP, colaP, razaP);
    Gato miGato(nombreG, edadG, pesoG, colaG, colorG);
    Loro miLoro(nombreL, edadL, pesoL, envergaduraL, hablaL);
    Aguila miAguila(nombreA, edadA, pesoA, envergaduraA, agudezaA);

    cout << "\n" << string(50, '=') << endl;
    cout << "           INFORMACION DE LOS ANIMALES" << endl;
    cout << string(50, '=') << endl;

    // Mostrar informacion y sonido de todos los animales
    miPerro.mostrarInfo();
    miPerro.hacerSonido();
    
    miGato.mostrarInfo();
    miGato.hacerSonido();

    miLoro.mostrarInfo();
    miLoro.hacerSonido();

    miAguila.mostrarInfo();
    miAguila.hacerSonido();

    // Ejemplo de uso de setters
    cout << "\n--- CAMBIOS CON SETTERS ---" << endl;
    miGato.setPeso(miGato.getPeso() + 0.1); 
    miAguila.setAgudezaVisual(10.0); 

    cout << miGato.getNombre() << " (Gato) nuevo peso: " << miGato.getPeso() << " kg." << endl;
    cout << miAguila.getNombre() << " (Aguila) nueva agudeza: " << miAguila.getAgudezaVisual() << "/10." << endl;

    return 0;
}