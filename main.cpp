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

    bool win = 0;

    int velocity = 100;
    char key;

    int movements = 0;

    int fruitsEaten = 0;

    bool challenge = 0;

    int score = 0;

    string name = "Player";

    bool autoplay = 0;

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

void playEatSound()
{
    PlaySound(TEXT("eat.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void playDieSound()
{
    PlaySound(TEXT("die.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

const int MAX_PLAYERS = 200; // limite para o ranking

// grava (append) o jogador atual no arquivo (formato: nome - score)
void rankingWriting(const players &p)
{
    ofstream rankWrite;
    rankWrite.open("ranking.txt", ios::app);
    if (!rankWrite.is_open()) return;
    rankWrite << p.name << " - " << p.score << endl;
}

// carrega o arquivo de ranking para um vetor fixo, retorna quantos foram lidos
int loadRanking(players rankingList[])
{
    ifstream file("ranking.txt");
    if (!file.is_open()) return 0;

    int count = 0;
    string line;
    while (count < MAX_PLAYERS && getline(file, line))
    {
        size_t sep = line.find(" - ");
        if (sep != string::npos)
        {
            rankingList[count].name = line.substr(0, sep);
            rankingList[count].score = stoi(line.substr(sep + 3));
            count++;
        }
    }

    file.close();
    return count;
}

// ordena o vetor rankingList (count elementos) por score decrescente (bubble sort)
void sortRanking(players rankingList[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (rankingList[j].score < rankingList[j + 1].score)
            {
                players temp = rankingList[j];
                rankingList[j] = rankingList[j + 1];
                rankingList[j + 1] = temp;
            }
        }
    }
}

// salva o ranking ordenado (sobrescreve o arquivo)
void saveSortedRanking(players rankingList[], int count)
{
    ofstream file("ranking.txt", ios::trunc);
    if (!file.is_open()) return;

    for (int i = 0; i < count; i++)
    {
        file << rankingList[i].name << " - " << rankingList[i].score << endl;
    }

    file.close();
}

// mostra no console os N primeiros do ranking (ou todos, se count < N)
void printRanking(players rankingList[], int count, int N = 10)
{
    cout << "\n\n===== RANKING =====\n";
    int limit = (count < N) ? count : N;
    for (int i = 0; i < limit; i++)
    {
        cout << (i + 1) << " - " << rankingList[i].name << " : " << rankingList[i].score << endl;
    }
    cout << "===================\n\n";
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

    }
    while (p.difficulty < 1 || p.difficulty > 3);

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

void enterPlayerName(players &p)
{
    system("cls");
    cout << "=============================\n";
    cout << "       DIGITE SEU NOME       \n";
    cout << "=============================\n";
    cout << "Nome: ";
    cin >> p.name; // lê diretamente no string da struct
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
        cout << "   5 - Auto Play\n";
        cout << "   6 - Usuario\n";
        cout << "   7 - Sair\n";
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
        players rankingList[MAX_PLAYERS];
        int count = loadRanking(rankingList);
        sortRanking(rankingList, count);
        printRanking(rankingList, count);
        system("pause");
        starterMenu(p); // volta ao menu
        break;
    }
    case 3:
    {
        difficultyMenu(p);
        starterMenu(p);
        break;
    }
    case 4:
    {
        system("cls");
        p.challenge = 1;
        break;
    }
    case 5:
    {
        system("cls");
        p.autoplay = 1;
        break;
    }
    case 6:
    {
        enterPlayerName(p);
        starterMenu(p);
        break;
    }
    case 7:
    {
        exit(0);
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
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    for (int i = 0; i < 26; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            bool snake_printed = 0;
            for (int k = 0; k < p.snake_size; k++)
            {
                if (p.y[k] == i && p.x[k] == j)
                {
                    if (k == 0)
                    {
                        SetConsoleTextAttribute(hConsole, 10); // verde brilhante
                        cout << snake_head;
                    }
                    else
                    {
                        SetConsoleTextAttribute(hConsole, 2); // verde
                        cout << snake_body;
                    }
                    snake_printed = 1;
                    break;
                }
            }
            if (!snake_printed)
            {
                switch(p.m[i][j])
                {
                case 0: // caminho
                    SetConsoleTextAttribute(hConsole, 7); // branco padrão
                    cout << " ";
                    break;
                case 1: // parede
                    SetConsoleTextAttribute(hConsole, 8); // cinza claro
                    cout << char(219);
                    break;
                case 2: // fruta
                    SetConsoleTextAttribute(hConsole, 12); // vermelho
                    cout << char(162);
                    break;
                case 3: // item
                    SetConsoleTextAttribute(hConsole, 14); // amarelo
                    cout << char(63);
                    break;
                case 4: // fruta desafio
                    SetConsoleTextAttribute(hConsole, 13); // magenta
                    cout << char(163);
                    break;
                }
            }
        }
        cout << endl;
    }
    SetConsoleTextAttribute(hConsole, 7); // volta para branco padrão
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
    if (p.challenge)
    {
        if (p.m[p.y[0]][p.x[0]] == 4)
        {
            p.snake_size--;
            p.fruitsEaten += 1;
            playEatSound(); // <<< SOM QUANDO COME A FRUTA <<<
            p.m[p.y[0]][p.x[0]] = 0;
            bool free_position = 0;

            while (!free_position)
            {
                p.x_fruit = rand() % 17 + 1;
                p.y_fruit = rand() % 18 + 1;

                free_position = 1;

                for (int i = 0; i < p.snake_size; i++)
                {
                    if (p.x_fruit == p.x[i] && p.y_fruit == p.y[i])
                    {
                        free_position = 0;
                    }
                    if (p.m[p.y_fruit][p.x_fruit] == 3 || p.m[p.y_fruit][p.x_fruit] == 2)
                    {
                        free_position = 0;
                    }
                }
            }

            p.m[p.y_fruit][p.x_fruit] = 4;
        }
    }
    if (p.m[p.y[0]][p.x[0]] == 2)
    {
        p.fruitsEaten += 1;
        playEatSound(); // <<< SOM QUANDO COME A FRUTA <<<
        p.m[p.y[0]][p.x[0]] = 0;

        if (p.snake_size < 99)
        {
            p.snake_size++;
        }

        bool free_position = 0;

        while (!free_position)
        {
            p.x_fruit = rand() % 18 + 1;
            p.y_fruit = rand() % 17 + 1;

            free_position = 1;

            for (int i = 0; i < p.snake_size; i++)
            {
                if (p.x_fruit == p.x[i] && p.y_fruit == p.y[i])
                {
                    free_position = 0;
                }
                if (p.m[p.y_fruit][p.x_fruit] == 3 || p.m[p.y_fruit][p.x_fruit] == 4)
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

        if (p.m[p.y[0]][p.x[0]] == 1)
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
        if (p.m[p.y[0]][p.x[0]] == 1)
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
        if (p.m[p.y[0]][p.x[0]] == 1)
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
        if (p.m[p.y[0]][p.x[0]] == 1)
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

// Função de checagem de movimento válido
bool canMoveTo(int x, int y, players &p)
{
    // Checa limites do mapa
    if (x < 0 || x >= 20 || y < 0 || y >= 26)
        return false;

    // Checa paredes
    if (p.m[y][x] == 1)
        return false;

    // Checa corpo da cobra
    for (int i = 0; i < p.snake_size; i++)
    {
        if (p.x[i] == x && p.y[i] == y)
            return false;
    }

    return true;
}

// IA completa
void ia(players &p)
{
    bool moved = false;

    // DIREÇÃO HORIZONTAL
    if (!moved && p.x[0] > p.x_fruit && canMoveTo(p.x[0]-1, p.y[0], p) && p.snake_direction != 4)
    {
        p.snake_direction = 3; // esquerda
        moved = true;
    }
    else if (!moved && p.x[0] < p.x_fruit && canMoveTo(p.x[0]+1, p.y[0], p) && p.snake_direction != 3)
    {
        p.snake_direction = 4; // direita
        moved = true;
    }

    // DIREÇÃO VERTICAL
    if (!moved && p.x[0] == p.x_fruit)
    {
        if (p.y[0] > p.y_fruit && canMoveTo(p.x[0], p.y[0]-1, p) && p.snake_direction != 2)
        {
            p.snake_direction = 1; // cima
            moved = true;
        }
        else if (p.y[0] < p.y_fruit && canMoveTo(p.x[0], p.y[0]+1, p) && p.snake_direction != 1)
        {
            p.snake_direction = 2; // baixo
            moved = true;
        }
    }

    // FALLBACK: tenta qualquer direção segura
    if (!moved)
    {
        if (canMoveTo(p.x[0], p.y[0]-1, p) && p.snake_direction != 2)
            p.snake_direction = 1; // cima
        else if (canMoveTo(p.x[0], p.y[0]+1, p) && p.snake_direction != 1)
            p.snake_direction = 2; // baixo
        else if (canMoveTo(p.x[0]-1, p.y[0], p) && p.snake_direction != 4)
            p.snake_direction = 3; // esquerda
        else if (canMoveTo(p.x[0]+1, p.y[0], p) && p.snake_direction != 3)
            p.snake_direction = 4; // direita
        // Se nenhuma direção é segura, a cobra vai continuar na mesma direção e colidir
    }
}




void resetSnake(players &p)
{
    p.snake_size = 3;

    // posição inicial da cabeça
    p.x[0] = 5;
    p.y[0] = 3;

    // cauda segue a cabeça
    for (int i = 1; i < p.snake_size; i++)
    {
        p.x[i] = -1;
        p.y[i] = -1;
    }
}

void levelComplete(players &p)
{
    if (!p.challenge)
    {
        if (p.fruitsEaten >= 5)
        {
            if (p.currentLevel < 3)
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
                p.life = 1;
                p.snake_direction = 2;
                resetSnake(p);
                p.item_active = false;
                p.shield = false;
                p.star = false;
                p.fruitsEaten = 0;
                p.x_fruit = 5;
                p.y_fruit = 5;

                renderLvl(p);
                system("cls");
            }
            else
            {
                // Se já era o último nível, marca vitória
                p.win = true;
            }
        }
    }

    else
    {


        if (p.snake_size == 1)
        {
            p.win = 1;
        }
    }
}


void score (players &p)
{
    p.score += ((p.difficulty * 2) * (p.currentLevel) - p.movements);
    if (p.star)
    {
        p.score *= 2;
    }
}

void victory (players &p)
{
    system("cls");

    cout << "======================================" << endl;
    cout << "          PARABÉNS, VOCÊ VENCEU!      " << endl;
    cout << "======================================" << endl;
    cout << endl;
    cout << "Frutas comidas: " << p.fruitsEaten << endl;
    cout << "Movimentos realizados: " << p.movements << endl;
    cout << "Nível alcançado: " << p.currentLevel << endl;
    cout << endl;
    cout << "Obrigado por jogar SNAKE CLASSIC!" << endl;
    cout << endl;
    cout << "Pressione qualquer tecla para voltar ao menu..." << endl;

    if (p.autoplay)
    {
        p.autoplay = 0;
    }
    if (p.challenge)
    {
        p.challenge = 0;
    }

    score(p);
    rankingWriting(p);

    _getch(); // pausa esperando tecla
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
        p.life = 1;
        p.win = false;
        p.snake_direction = 2;
        p.currentLevel = 1;
        p.item_active = false;
        p.shield = false;
        p.star = false;
        p.fruitsEaten = 0;
        p.x_fruit = 5;
        p.y_fruit = 5;
        p.snake_direction = 2;

        renderLvl(p);       // carrega o mapa do level atual

        if (p.challenge)
        {
            p.m[9][16] = 4;
            p.snake_size = 99;
        }
        else
        {
            p.snake_size = 3;
        }
        resetSnake(p);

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

            if (p.autoplay == 1)
            {
                ia(p);
            }

            DWORD now = GetTickCount();
            if (now - lastMoveSnake >= moveSnakeDelay)
            {
                snake_movement(p);
                items(p);
                lastMoveSnake = now;
            }

            conditions(p);

            levelComplete(p);

            if (p.win)
            {
                victory(p);
            }

            // Se morrer, sai do loop e volta para o menu
            if (p.life < 1 || p.win)
                break;
        }

        // ======= GAME OVER =======
        if (p.life < 1)
        {
            system("cls");
            cout << "==========================\n";
            cout << "        GAME OVER         \n";
            cout << "==========================\n";
            cout << "Pressione qualquer tecla para voltar ao menu...\n";
            system("pause");
        }
        if (p.autoplay)
        {
            p.autoplay = 0;
        }
        if (p.challenge)
        {
            p.challenge = 0;
        }
        score(p);
        rankingWriting(p);

        // Loop reinicia automaticamente → volta ao menu
    }

    return 0;
}
