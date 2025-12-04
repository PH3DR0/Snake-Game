/**
    Estrutura inicial para um jogo
    versão: 0.1 (Prof. Alex,  Adaptado Prof. Felski)
    Versão: 0.2 (Pedro Brasil)
*/
#include <iostream>
#include <windows.h>
#include <fstream>
#include <conio.h>
#include <ctime>
#include <mmsystem.h>

using namespace std;

/*####################################
                STRUCTS
####################################*/
struct players
{
    int x[100], y[100];
    int x_fruit, y_fruit; //Fruta
    int x_item, y_item; //Itens
    bool item_active = 0; //Verifica se item já está spawnado
    int m[26][20]; //26 linhas por 20 colunas
    int speed; //Velocidade da Snake
    int life = 1; //Itens
    bool shield = 0, star; //Itens
    int difficulty = 2;
    int snake_size;
    int snake_direction = 1;

    int velocity = 100;
    char key;

    int movements = 0;

    int fruitsEaten = 0;

    int currentLevel; //level
    bool levelCompleted = false;
};

/*####################################
            VARS GLOBAIS
####################################*/
//Será chamado na verificação da posição e servirá para printar o corpo da Snake
const char snake_head = 'Q';
const char snake_body =  'o';
int opcao;

/*####################################
                 MENU
####################################*/

void playEatSound() {
    PlaySound(TEXT("eat.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void playDieSound() {
    PlaySound(TEXT("die.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void difficultyMenu (players &p)
{
    do
    {
    system("cls"); // limpa a tela

    cout << "=========================================\n";
    cout << "          S N A K E   C L A S S I C      \n";
    cout << "=========================================\n";
    cout << "               DIFICULDADE\n";
    cout << "-----------------------------------------\n";
    cout << "   1 - Facil     (Velocidade 150 ms)\n";
    cout << "   2 - Medio     (Velocidade 100 ms)\n";
    cout << "   3 - Dificil   (Velocidade  80 ms)\n";
    cout << "-----------------------------------------\n";
    cout << "Selecione uma opcao (1 a 3): ";

    cin >> p.difficulty;

        } while (p.difficulty < 1 || p.difficulty > 3);

    switch (p.difficulty)
    {
    case 1:
        p.velocity = 150;
        break;

    case 2:
        p.velocity = 100;
        break;

    case 3:
        p.velocity = 80;
        break;
    }
}

void starterMenu (players &p)
{
    do
    {
        system("cls"); // limpa a tela

        cout << "=========================================\n";
        cout << "          S N A K E   C L A S S I C      \n";
        cout << "=========================================\n";
        cout << "                 M E N U\n";
        cout << "-----------------------------------------\n";
        cout << "   1 - Jogar\n";
        cout << "   2 - Ranking\n";
        cout << "   3 - Dificuldade\n";
        cout << "   4 - Modo Desafio\n";
        cout << "   5 - Modo Troll\n";
        cout << "   6 - Sair\n";
        cout << "-----------------------------------------\n";
        cout << "Selecione uma opcao (1 a 6): ";

        cin >> opcao;

    }
    while (opcao < 1 || opcao > 6);

    switch (opcao)
    {
    case 1:
    {
        system("cls");
        break;
    }
    case 2:
    {
        //ADD RANK
        break;
    }
    case 3:
    {
        difficultyMenu(p);
        starterMenu(p);
        break;
    }
    }
}

/*####################################
                MAPA
####################################*/
void renderLvl(players &p)
{
    ifstream loadMap;

    if (p.currentLevel == 1)
    {
        loadMap.open("map_lvl_1.txt");
    }

    if (p.currentLevel == 2)
    {
        loadMap.open("map_lvl_2.txt");
    }

    if (p.currentLevel == 3)
    {
        loadMap.open("map_lvl_3.txt");
    }

    for (int i = 0; i < 26; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            loadMap >> p.m[i][j];
        }
    }
}

void renderLvl_2(players &p)
{
    ifstream loadMap;
    loadMap.open("map_lvl_2.txt");

    for (int i = 0; i < 26; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            loadMap >> p.m[i][j];
        }
    }
}

void cout_map (players &p)
{
    ///Imprime o jogo: mapa e personagem.

    for (int i = 0; i < 26; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            bool snake_printed = 0;
            for (int k = 0; k < p.snake_size; k++)
            {
                //Verifica se a posição foi preenchida por uma parte da Snake
                if (p.y[k] == i && p.x[k] == j)
                {
                    //Se for preenchida na primeira iteração (k = 0), printa a cabeça
                    if (k == 0)
                    {
                        cout << snake_head;
                    }
                    //Se k > 1 printa o corpo
                    else
                    {
                        cout << snake_body;
                    }
                    snake_printed = 1;
                    break;
                }
            } //int k
            if (snake_printed == 0)
            {
                switch(p.m[i][j])
                {
                case 0: //Caminho
                    cout << " ";
                    break;
                case 1:
                    cout << char(219);
                    break;
                case 2:
                    cout << char(162);
                    break;
                case 3:
                    cout << char(63);
                    break;
                } //Fim switch
            }
        } //int j
        cout << endl;
    } //int i
}

/*####################################
          TECLA PRESSIONADA
####################################*/
void pressed_key (players &p)
{
    ///executa os movimentos
    if ( _kbhit() )
    {
        p.key = getch();
        switch(p.key)
        {
        case 72:
        case 'w': ///cima
            if (p.snake_direction != 2)
            {
                p.snake_direction = 1;
                p.movements += 1;
            }
            break;
        case 80:
        case 's': ///baixo
            if (p.snake_direction != 1)
            {
                p.snake_direction = 2;
                p.movements += 1;
            }
            break;
        case 75:
        case 'a': ///esquerda
            if (p.snake_direction != 4)
            {
                p.snake_direction = 3;
                p.movements += 1;
            }
            break;
        case 77:
        case 'd': ///direita
            if (p.snake_direction != 3)
            {
                p.snake_direction = 4;
                p.movements += 1;
            }
            break;
        } //Fim switch
    }
}

/*####################################
                ITENS
####################################*/
void items(players &p)
{
    if (p.m[p.y[0]][p.x[0]] == 3)
    {
        p.m[p.y_item][p.x_item] = 0;
        p.item_active = 0;

        int sorteio = rand() % 100 + 1;

        if (sorteio <= 50)
        {
            p.life += 1;
        }
        else if (sorteio <= 80)
        {
            p.star = 1;
        }
        else
        {
            p.shield = 1;
        }

    }
    // Se já existe um item no mapa, não gera outro
    if (p.item_active)
        return;

    int sorteio = rand() % 100 + 1;

    // 30% de chance
    if (sorteio <= 30)
    {
        bool free_position = false;

        while (!free_position)
        {
            p.x_item = rand() % 18  + 1;
            p.y_item = rand() % 24 + 1;

            free_position = true;

            // 1) Não pode estar na cobra
            for (int i = 0; i < p.snake_size; i++)
            {
                if (p.x_item == p.x[i] && p.y_item == p.y[i])
                {
                    free_position = false;
                    break;
                }
            }

            // 2) Não pode estar na fruta
            if (p.m[p.y_item][p.x_item] == 2)
                free_position = false;

            // 3) Não pode estar outro item
            if (p.m[p.y_item][p.x_item] == 3)
                free_position = false;
        }

        // Marca item no mapa
        p.m[p.y_item][p.x_item] = 3;

        p.item_active = true;
    }
}


/*####################################
                FRUTA
####################################*/
void fruit (players &p)
{
    if (p.m[p.y[0]][p.x[0]] == 2)
    {
        p.snake_size++;
        p.fruitsEaten += 1;
        playEatSound(); // <<< SOM QUANDO COME A FRUTA <<<
        p.m[p.y[0]][p.x[0]] = 0;
        bool free_position = 0;

        while (!free_position)
        {
            p.x_fruit = rand() % 5 + 1;
            p.y_fruit = rand() % 5 + 1;

            free_position = 1;

            for (int i = 0; i < p.snake_size; i++)
            {
                if (p.x_fruit == p.x[i] && p.y_fruit == p.y[i])
                {
                    free_position = 0;
                }
                if (p.m[p.y_fruit][p.x_fruit] == 3)
                {
                    free_position = 0;
                }
            }
        }

        p.m[p.y_fruit][p.x_fruit] = 2;
    }
}

/*####################################
          MOVIMENTO DA SNAKE
####################################*/

void snake_movement (players &p)
{
    for (int i = p.snake_size; i > 0; i--)
    {
        p.x[i] = p.x[i-1];
        p.y[i] = p.y[i-1];
    }
    switch (p.snake_direction)
    {
    case 1: ///cima
        p.y[0]--;
        break;
    case 2: ///baixo
        p.y[0]++;
        break;
    case 3: ///esquerda
        p.x[0]--;
        break;
    case 4: ///direita
        p.x[0]++;
        break;
    }
}

void conditions (players &p)
{

    ///COLISÃO NO CORPO
    for (int i = 1; i < p.snake_size; i++)
    {
        if (p.x[0] == p.x[i] && p.y[0] == p.y[i])
        {
            p.life -= 1;
            playDieSound();
        }
    }

    if (p.snake_direction == 1)
    {

        if (p.m[p.y[0] - 1][p.x[0]] == 1)
        {
            if (p.shield == 1)
            {
                p.snake_direction = 2;
            }
            else
            {
                p.snake_direction = 2;
                playDieSound();
                p.life -= 1;
            }
        }
    }

    if (p.snake_direction == 2)
    {
        if (p.m[p.y[0] + 1][p.x[0]] == 1)
        {
            if (p.shield == 1)
            {
                p.snake_direction = 1;
            }
            else
            {
                p.snake_direction = 1;
                playDieSound();
                p.life -= 1;
            }
        }
    }

    if (p.snake_direction == 3)
    {
        if (p.m[p.y[0]][p.x[0] - 1] == 1)
        {
            if (p.shield == 1)
            {
                p.snake_direction = 4;
            }
            else
            {
                p.snake_direction = 4;
                playDieSound();
                p.life -= 1;
            }
        }
    }

    if (p.snake_direction == 4)
    {
        if (p.m[p.y[0]][p.x[0 ] + 1] == 1)
        {
            if (p.shield == 1)
            {
                p.snake_direction = 3;
            }
            else
            {
                p.snake_direction = 3;
                playDieSound();
                p.life -= 1;
            }
        }
    }
}

void stats(players &p)
{
    cout << "Tempo jogado: " << endl;
    cout << "Score: " << endl;
    cout << "Vidas: " << p.life << endl;
    cout << "Shield: " << (p.shield == 1 ? "ON" : "OFF") << endl;
    cout << "Star Blessing: " << (p.star == 1 ? "ON" : "OFF") << endl;
    cout << "Movimentos: " << p.movements << endl;
}

void levelComplete(players &p)
{
    if (p.fruitsEaten >= 5)
    {
        p.currentLevel++;
        p.fruitsEaten = 0;

        system("cls");
        cout << "=============================\n";
        cout << "  PARABÉNS! FASE CONCLUÍDA! \n";
        cout << "  Indo para o nível " << p.currentLevel << "\n";
        cout << "=============================\n";
        system("pause");

        // reseta posição
        p.x[0] = 5;
        p.y[0] = 3;

        p.snake_size = 3;

        // carrega novo mapa imediatamente
        renderLvl(p);
    }
}

int main()
{
    ///CONFIGURAÇÕES DO CONSOLE (não mexi)
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(out, &cursorInfo);

    short int CX=0, CY=0;
    COORD coord;
    coord.X = CX;
    coord.Y = CY;

    srand(time(NULL));

    players p;

    // ======= LOOP DO MENU =======
    while (true)
    {
        starterMenu(p);     // Escolhe Jogar, Dificuldade etc.

        // Ao começar um jogo, resetamos o jogador
        p.life = 10;
        p.snake_size = 3;
        p.snake_direction = 2;
        p.x[0] = 5;
        p.y[0] = 3;
        p.currentLevel = 1;
        p.item_active = false;
        p.shield = false;
        p.star = false;
        p.fruitsEaten = 0;

        renderLvl(p);       // carrega o mapa do level atual

        DWORD lastMoveSnake = GetTickCount();
        DWORD moveSnakeDelay = p.velocity;

        // ======= LOOP DA PARTIDA =======
        while (p.life > 0)
        {
            SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);

            fruit(p);
            cout_map(p);
            stats(p);

            pressed_key(p);

            DWORD now = GetTickCount();
            if (now - lastMoveSnake >= moveSnakeDelay)
            {
                snake_movement(p);
                items(p);
                lastMoveSnake = now;
            }

            conditions(p);
            levelComplete(p);

            // Se morrer, sai do loop e volta para o menu
            if (p.life < 1)
                break;
        }

        // ======= GAME OVER =======
        system("cls");
        cout << "==========================\n";
        cout << "        GAME OVER         \n";
        cout << "==========================\n";
        cout << "Pressione qualquer tecla para voltar ao menu...\n";
        system("pause");
        // Loop reinicia automaticamente → volta ao menu
    }

    return 0;
}
