#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

//------------------------------------------------------
// Clase base Persona
//------------------------------------------------------
class persona {
protected:
    string nombre;
    int edad;
    string cedula;

public:
    persona(string nomper, int edadper, string ccper) {
        nombre = nomper;
        edad = edadper;
        cedula = ccper;
    }

    string getNombre() { return nombre; }
    int getEdad() { return edad; }
    string getCedula() { return cedula; }

    void setNombre(string nomper) { nombre = nomper; }
    void setEdad(int edadper) { edad = edadper; }
    void setCedula(string ccper) { cedula = ccper; }

    virtual void mostrarInfo() {
        cout << "Nombre: " << nombre << "\nEdad: " << edad << "\nCedula: " << cedula << endl;
    }

    virtual ~persona() {}
};

//------------------------------------------------------
// Clase Profesor
//------------------------------------------------------
class profesor : public persona {
private:
    string especialidad;
    int anosexperiencia;
    int numeroestudiantes;

public:
    profesor(string nomper, int edadper, string ccper, string especiapro, int anosexp, int numstd)
        : persona(nomper, edadper, ccper) {
        especialidad = especiapro;
        anosexperiencia = anosexp;
        numeroestudiantes = numstd;
    }

    bool estaDisponible(int horaDelDia) {
        return horaDelDia >= 8 && horaDelDia <= 17;
    }

    void mostrarInfo() override {
        cout << "\n---Informacion del profesor---" << endl;
        persona::mostrarInfo();
        cout << "Especialidad: " << especialidad
             << "\nAños de experiencia: " << anosexperiencia
             << "\nNumero de estudiantes: " << numeroestudiantes << endl;
    }
};

//------------------------------------------------------
// Clase Personal
//------------------------------------------------------
class personal : public persona {
private:
    string puesto;
    string departamento;
    double salario;

public:
    personal(string nomper, int edadper, string ccper, string puestito, string deparper, double salarioper)
        : persona(nomper, edadper, ccper) {
        puesto = puestito;
        departamento = deparper;
        salario = salarioper;
    }

    double calcularSalarioMensual() { return salario; }

    void mostrarInfo() override {
        cout << "\n---Informacion del personal---" << endl;
        persona::mostrarInfo();
        cout << "Puesto: " << puesto
             << "\nDepartamento: " << departamento
             << "\nSalario: $" << salario << endl;
    }
};

//------------------------------------------------------
// Clase Curso
//------------------------------------------------------
class curso {
private:
    string codigo;
    string nombrecurso;
    int creditos;
    string profe;
    double nota;

public:
    curso(string codigocur, string nombrecur, int creditoscur, string profecur)
        : codigo(codigocur), nombrecurso(nombrecur), creditos(creditoscur), profe(profecur), nota(0) {}

    string getNombreCurso() { return nombrecurso; }
    double getNota() { return nota; }
    void setNota(double n) { nota = n; }
};

//------------------------------------------------------
// Clase Estudiante
//------------------------------------------------------
class estudiante : public persona {
private:
    string carrera;
    double promedio;
    int semestre;
    vector<curso*> cursos;

public:
    estudiante(string nomper, int edadper, string ccper, string carrerita, double promediostd, int semestrestd)
        : persona(nomper, edadper, ccper) {
        carrera = carrerita;
        promedio = promediostd;
        semestre = semestrestd;
    }

    void setPromedio(double promediostd) {
        if (promediostd < 0 || promediostd > 5) {
            cout << "El promedio debe estar entre 0 y 5" << endl;
            promedio = 0;
        } else {
            promedio = promediostd;
        }
    }

    void setSemestre(int semestrestd) {
        if (semestrestd < 0) {
            cout << "El semestre debe ser mayor a 0" << endl;
            semestre = 0;
        } else {
            semestre = semestrestd;
        }
    }

    void matricularCurso(curso* c) {
        cursos.push_back(c);
        cout << nombre << " se ha matriculado en el curso: " << c->getNombreCurso() << endl;
    }

    void verCalificaciones() {
        cout << "Calificaciones de " << nombre << ":" << endl;
        for (auto c : cursos) {
            cout << c->getNombreCurso() << " -> " << c->getNota() << endl;
        }
    }

    double calcularPromedioActual() {
        if (cursos.empty()) return 0;
        double suma = 0;
        for (auto c : cursos) suma += c->getNota();
        return suma / cursos.size();
    }

    void mostrarInfo() override {
        cout << "\n---Informacion del estudiante---" << endl;
        persona::mostrarInfo();
        cout << "Carrera: " << carrera << "\nPromedio: " << promedio << "\nSemestre: " << semestre << endl;
    }
};

//------------------------------------------------------
// Main de prueba
//------------------------------------------------------
int main() {
    estudiante e1("Juan", 20, "12345", "Ingeniería", 4.2, 5);
    profesor p1("Carlos", 45, "67890", "Matemáticas", 15, 30);
    personal per1("Ana", 35, "54321", "Secretaria", "Administración", 2500);

    curso c1("MAT101", "Cálculo", 4, "Carlos");
    curso c2("PROG202", "Programación", 3, "Laura");

    e1.matricularCurso(&c1);
    e1.matricularCurso(&c2);

    c1.setNota(4.5);
    c2.setNota(3.8);

    e1.mostrarInfo();
    e1.verCalificaciones();
    cout << "Promedio actual: " << e1.calcularPromedioActual() << endl;

    p1.mostrarInfo();
    cout << "Profesor disponible a las 10am? " << (p1.estaDisponible(10) ? "Sí" : "No") << endl;

    per1.mostrarInfo();
    cout << "Salario mensual del personal: $" << per1.calcularSalarioMensual() << endl;

    return 0;
}
