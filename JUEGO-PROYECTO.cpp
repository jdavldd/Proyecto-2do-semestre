#include <windows.h>
#include <ctime>
#include <cmath>
#include <random>
#include <conio.h>
#include <cstdlib>
#include <iostream>
using namespace std;
    const int filas = 25;
    const int cols = 15;
    int pX = 5;
    int pY = 5;
    int eX, e2X;
    int eY, e2Y;
    int kX, kY;
    int hX, hY;
    bool salida=false;
    int vidas = 3;
    int opcion;
    char map[filas][cols];

void crearMapa(){
	// inicializamos el mapa con puntos
        for (int i = 0; i < filas; i++){
            for (int j = 0; j < cols; j++)
            {
                map[i][j] = '.';
            }
        }

        // paredes
        for (int i = 0; i < filas; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (rand() % 7 == 0)
                { // generar una pared con una probabilidad de 1/7
                    map[i][j] = '#';
                }
            }
        }

        // sobre escribimos los bordes del mapa con #
        for (int i = 0; i < cols; i++)
        {
            map[0][i] = '#';         // borde superior
            map[filas - 1][i] = '#'; // borde inferior
        }
        for (int j = 0; j < filas; j++)
        {
            map[j][0] = '#';        // borde izquierdo
            map[j][cols - 1] = '#'; // borde derecho
        }
}
void imprimirMapa(){
	
    system("cls");
    std::cout<<"Tienes "<<vidas<<" restante(s), 'q' para salir. "<<endl;
    std::cout<<endl;
	// imprimimos el mapa con los bordes
        for (int i = 0; i < filas; i++){
            for (int j = 0; j < cols; j++){
                    if (i == pX && j == pY)
                    {
                       std::cout << "P "; // imprimir el jugador
                    }
                    else if (i == eX && j == eY)
                    {                            
                        std::cout << "E ";
                    }
                    else if (i == e2X && j == e2Y)
                    {
                        std::cout << "E ";
                    }
                    else if (i == kY && j == kX && map[i][j] == 'K') 
                    {
                        std::cout << "K "; 
                    }
                    else if (i == hY && j == hX && map[i][j] == 'H') {
                        std::cout << "H ";
                    }
                    else
                    {
                        std::cout << map[i][j] << " ";
                    }
                }
                    std::cout << endl;
            }
	
}
void generarElementos(){
    pX=5; pY=5;   

    eX = 1 + rand() % 23;
    eY = 1 + rand() % 13;
    map[eX][eY] = 'E';

    e2X = 8 + rand() % 15;
    e2Y = 1 + rand() % 13;
    map[e2X][e2Y] = 'E';
        
    do{
        kX = 14 + rand() % 9;
        kY = 1 + rand() % 13;
    } while (map[kX][kY] == '#');
    map[kX][kY] = 'K';

    int lado = rand() % 5;
    bool salida=false;
    
    while(!salida){
        if (lado == 0)
        {
            hX = 0;
            hY = rand() % 5;
            if(map[hX+1][hY]=='.'){
                map[hX][hY]='H';
                salida=true;
            }
        }
        else if (lado == 1){
            hX = filas - 1;
            hY = rand() % 5;
            if(map[hX-1][hY]=='.'){
                map[hX][hY]='H';
                salida=true;
            }
        }
        else if (lado == 2){
            hX = rand() % 5;
            hY = 0;
            if(map[hX][hY+1]=='.'){
                map[hX][hY]='H';
                salida=true;
            }
        }
        else
        {
            hX = rand() % 5;
            hY = cols - 1;
            if(map[hX][hY-1]=='.'){
                map[hX][hY]='H';
                salida=true;
            }
        }
        if(!salida){
            lado = rand() % 5;
        }
    }
}
void reiniciarNivel(){
    system("pause");

    crearMapa();
    generarElementos();
    imprimirMapa();
}
void imprimirMenu(){
	
    cout << "========================================\n";
    cout << "||          JUEGO  PROYECTO           ||\n";
    cout << "========================================\n";
    cout << "||                                    ||\n";
    cout << "||  1. Iniciar Partida                ||\n";
    cout << "||  2. Instrucciones                  ||\n";
    cout << "||  3. Salir                          ||\n";
    cout << "||                                    ||\n";
    cout << "========================================\n";
    cout << " Selecciona una opcion: ";
}
int main(){
    srand(time(0));

    //****************
    // MENU
    //****************
    while(opcion!=3){
    imprimirMenu();cin>>opcion;
    cout << "";
    while (opcion != 1 && opcion != 2 && opcion != 3){
        cout << "Opcion no valida, intente de nuevo: ";
        cin >> opcion;
    }

    system("cls");
    
     // ==========================================
     //             LÓGICA DEL JUEGO
     // ==========================================

    switch (opcion){
    case 1:{
        vidas=3;
        bool llave = false;
        bool juego_curso=true;

        crearMapa();
        generarElementos();
        imprimirMapa();
        //***************************
        // bucle principal del juego
        //***************************

        while(vidas>0 && juego_curso){
        
        bool ejecutando = true;
        while (ejecutando && juego_curso){

            if (_kbhit()){
                char tecla = getch();
                
                // JUGADOR 'P'
                switch (tecla){
                case 'w': // mover hacia arriba
                    if (map[pX - 1][pY] != '#')
                    {         // verificar que no haya un muro
                        pX--; // actualizar la posición del jugador
                    }
                    break;
                case 's': // mover hacia abajo
                    if (map[pX + 1][pY] != '#')
                    {
                        pX++;
                    }
                    break;
                case 'a': // mover hacia la izquierda
                    if (map[pX][pY - 1] != '#')
                    {
                        pY--;
                    }
                    break;
                case 'd': // mover hacia la derecha
                    if (map[pX][pY + 1] != '#')
                    {
                        pY++;
                    }
                    break;
                case 'q':
                    ejecutando = false;
                    break;
                }
                //***********************
                //movimiento del enemigo
                //***********************
                
                double dist = sqrt(pow(eX - pX, 2) + pow(eY - pY, 2));
                // ENEMIGO 1
                if (dist <= 10){
                    if (eX < pX && map[eX + 1][eY] != '#' && map[eX + 1][eY] != 'K' && map[eX+1][eY] == '.' && !(eX + 1 == e2X && eY == e2Y)){ 
                        eX++;
                        map[eX - 1][eY] = '.';
                    }
                    else if (eX > pX && map[eX - 1][eY] != '#' && map[eX - 1][eY] != 'K' && map[eX-1][eY] == '.' && !(eX - 1 == e2X && eY == e2Y)){ 
                        eX--;
                        map[eX + 1][eY] = '.';
                    }
                    else if (eY < pY && map[eX][eY + 1] != '#' && map[eX][eY + 1] != 'K' && map[eX][eY+1] == '.' && !(eX == e2X && eY + 1 == e2Y)){ 
                        eY++;
                        map[eX][eY - 1] = '.';
                    }
                    else if (eY > pY && map[eX][eY - 1] != '#' && map[eX][eY - 1] != 'K' && map[eX][eY-1] == '.' && !(eX == e2X && eY - 1 == e2Y)){ 
                        eY--;
                        map[eX][eY + 1] = '.';
                    }
                }
                // ENEMIGO 2
                double dist2 = sqrt(pow(e2X - pX, 2) + pow(e2Y - pY, 2));
                if (dist2 <= 10){
                    if (e2X < pX && map[e2X + 1][e2Y] != '#' && map[e2X + 1][e2Y] != 'K' && map[e2X+1][e2Y] == '.' && !(e2X + 1 == eX && e2Y == eY))
                    {
                        e2X++;
                        map[e2X - 1][e2Y] = '.';
                    }
                    else if (e2X > pX && map[e2X - 1][e2Y] != '#' && map[e2X - 1][e2Y] != 'K' && map[e2X-1][e2Y] == '.' && !(e2X - 1 == eX && e2Y == eY))
                    {
                        e2X--;
                        map[e2X + 1][e2Y] = '.';
                    }
                    else if (e2Y < pY && map[e2X][e2Y + 1] != '#' && map[e2X][e2Y + 1] != 'K' && map[e2X][e2Y+1] == '.' && !(e2X == eX && e2Y + 1 == eY))
                    {
                        e2Y++;
                        map[e2X][e2Y - 1] = '.';
                    }
                    else if (e2Y > pY && map[e2X][e2Y - 1] != '#' && map[e2X][e2Y - 1] != 'K' && map[e2X][e2Y-1] == '.' && !(e2X == eX && e2Y - 1 == eY))
                    {
                        e2Y--;
                        map[e2X][e2Y + 1] = '.';
                    }
                }

                system("cls");

                imprimirMapa();
                
                //*************
                //ENEMIGO TE ATRAPA
                //*************
                if(eX == pX && eY == pY || e2X == pX && e2Y == pY){
                vidas--;
                  if(vidas>0){
                    reiniciarNivel();   
                  }else{
                    system("cls");
                    juego_curso=false;
                    cout << "========================================\n";
                    cout << "||        H A S - P E R D I D O        ||\n";
                    cout << "========================================\n";
                  }
                }

                //****************************
                //LLAVE Y SALIDA DEL JUGADOR
                //****************************
                if (pX == kX && pY == kY){
                    map[kX][kY] = '.';
                    llave=true;
                    std::cout<< endl <<"recogiste la llave, ve a la salida. "<<endl;
                }

                //SI EL JUGADOR LLEGA SALIDA CON LLAVE
                if (pX == hX && pY == hY && llave){
                    system("cls");
                    cout << "========================================\n";
                    cout << "||        H A S - G A N A D O         ||\n";
                    cout << "========================================\n";
                    ejecutando=false;
                }

                imprimirMapa();

             }

          }           
          break;
        }


    }
    break;
    case 2:

        std::cout<<"-INSTRUCCIONES-"<<endl;
        std::cout<<endl;
        std::cout<<"P: Tu personaje."<<endl;
        std::cout<<"E: Enemigos."<<endl;
        std::cout<<"K: La llave."<<endl;
        std::cout<<"H: La salida."<<endl;
        std::cout<<"'.': Camino libre."<<endl;
        std::cout<<"'#': Paredes."<<endl;
        std::cout<<endl;
        std::cout<<"-CONTROLES-"<<endl;
        std::cout<<endl;
        std::cout<<"W: Arriba."<<endl;
        std::cout<<"A: Izquierda."<<endl;
        std::cout<<"S: Abajo."<<endl;
        std::cout<<"D: Derecha."<<endl;
        std::cout<<endl;
        std::cout<<"-OBJETIVO-"<<endl;
        std::cout<<endl;
        std::cout<<"El objetivo es recoger la llave para llegar a la salida"<<endl;
        std::cout<<"evitando los enemigos"<<endl;
        std::cout<<endl;
        std::cout<<"presione una tecla para volver al menu"<<endl;
        getch();
        system("cls");
        break;

    case 3:
        break;

    default:
        break;
    }

    }
    
    getch();
    return 0;
  }
