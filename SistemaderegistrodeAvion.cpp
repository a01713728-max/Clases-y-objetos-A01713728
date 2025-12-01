#include <iostream>
#include "Usuario.h"
#include "menu.h"

using namespace std;

class SistemaPrincipal
{
public:
    SistemaPrincipal()
    {
        int op;
        Usuario usuario;
        string nombre, correo, password;

        cout << "1- Iniciar Sesion\n2- Registrar Usuario\n";
        cin >> op;

        system("cls");

        switch (op)
        {
        case 1:
            if (usuario.IniciarSesion()) {
                Menu menu;
                menu.MostrarMenu();
            }
            else {
                cout << "Error al iniciar sesion\n";
            }
            break;

        case 2:
            cout << "Nombre: ";
            cin >> nombre;

            cout << "Correo: ";
            cin >> correo;

            cout << "Password: ";
            cin >> password;

            if (usuario.RegistrarUsuario(nombre, correo, password)) {
                Menu menu;
                menu.MostrarMenu();
            }
            else {
                cout << "Error al registrar usuario\n";
            }
            break;

        default:
            cout << "Opción inválida\n";
            break;
        }
    }
};

int main() {
    SistemaPrincipal sistema;
}
