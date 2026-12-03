
#include <iostream>
#include <string>
#include <cctype>
#include <windows.h>
#include <conio.h>
#include <ctime>

using namespace std;

const int WIDTH = 10;
const int HEIGHT = 20;

int gameDifficulty = 1;

// ================= FIGURE =================

class Figure
{
protected:
    int x, y;
    int blocks[4][2];

public:
    Figure(int startX, int startY,
        int a, int b, int c, int d,
        int e, int f, int g, int h)
    {
        x = startX;
        y = startY;

        blocks[0][0] = a;
        blocks[0][1] = b;

        blocks[1][0] = c;
        blocks[1][1] = d;

        blocks[2][0] = e;
        blocks[2][1] = f;

        blocks[3][0] = g;
        blocks[3][1] = h;
    }

    void MoveLeft()
    {
        x--;
    }

    void MoveRight()
    {
        x++;
    }

    void MoveDown()
    {
        y++;
    }

    int GetX() const
    {
        return x;
    }

    int GetY() const
    {
        return y;
    }

    int GetBlockX(int i) const
    {
        return blocks[i][0];
    }

    int GetBlockY(int i) const
    {
        return blocks[i][1];
    }

    void Rotate()
    {
        for (int i = 0; i < 4; i++)
        {
            int oldX = blocks[i][0];
            int oldY = blocks[i][1];

            blocks[i][0] = -oldY;
            blocks[i][1] = oldX;
        }
    }

    virtual ~Figure() {}
};

// ================= FIGURES =================

class IFigure : public Figure
{
public:
    IFigure(int x, int y)
        : Figure(x, y, 0, 1, 1, 1, 2, 1, 3, 1) {
    }
};

class OFigure : public Figure
{
public:
    OFigure(int x, int y)
        : Figure(x, y, 0, 0, 1, 0, 0, 1, 1, 1) {
    }
};

class TFigure : public Figure
{
public:
    TFigure(int x, int y)
        : Figure(x, y, 0, 0, 1, 0, 2, 0, 1, 1) {
    }
};

class LFigure : public Figure
{
public:
    LFigure(int x, int y)
        : Figure(x, y, 0, 0, 0, 1, 0, 2, 1, 2) {
    }
};

class JFigure : public Figure
{
public:
    JFigure(int x, int y)
        : Figure(x, y, 1, 0, 1, 1, 1, 2, 0, 2) {
    }
};

class SFigure : public Figure
{
public:
    SFigure(int x, int y)
        : Figure(x, y, 1, 0, 2, 0, 0, 1, 1, 1) {
    }
};

class ZFigure : public Figure
{
public:
    ZFigure(int x, int y)
        : Figure(x, y, 0, 0, 1, 0, 1, 1, 2, 1) {
    }
};

// ================= LANGUAGE NAME =================

class LanguageName
{
public:
    virtual void ShowLanguage() = 0;

    virtual ~LanguageName() {}
};

// ================= MAIN MENU LANGUAGE =================

class MainMenuLanguage
{
public:
    virtual void ShowMenu() = 0;

    virtual ~MainMenuLanguage() {}
};

// ================= GAME MENU LANGUAGE =================

class GameMenuLanguage
{
public:
    virtual void ShowGameMenu() = 0;
    virtual string StartGame() = 0;

    virtual ~GameMenuLanguage() {}
};

// ================= ACCOUNT LANGUAGE =================

class AccountLanguage
{
public:
    virtual string EnterNickname() = 0;
    virtual string EnterLogin() = 0;
    virtual string EnterPassword() = 0;
    virtual string EnterBirthday() = 0;

    virtual string IncorrectLogin() = 0;
    virtual string CorrectLogin() = 0;
    virtual string IncorrectPassword() = 0;
    virtual string LongPassword() = 0;
    virtual string DigitPassword() = 0;
    virtual string CorrectPassword() = 0;
    virtual string IncorrectDate() = 0;
    virtual string CorrectDate() = 0;
    virtual string AccountCreated() = 0;

    virtual ~AccountLanguage() {}
};

// ================= SETTINGS LANGUAGE =================

class SettingsLanguage
{
public:
    virtual string SettingsTitle() = 0;
    virtual string LanguageSettings() = 0;
    virtual string DifficultySettings() = 0;
    virtual string Back() = 0;
    virtual string InvalidChoice() = 0;

    virtual string Easy() = 0;
    virtual string Medium() = 0;
    virtual string Hard() = 0;
    virtual string DifficultySelected() = 0;

    virtual ~SettingsLanguage() {}
};

// ================= LANGUAGE =================

class Language : public LanguageName,
    public MainMenuLanguage,
    public GameMenuLanguage,
    public AccountLanguage,
    public SettingsLanguage
{
public:
    virtual ~Language() {}
};

// ================= ENGLISH =================

class EnglishLanguage : public Language
{
public:
    void ShowLanguage() override
    {
        cout << "English\n";
    }

    void ShowMenu() override
    {
        cout << "Welcome to the Tetris game!\n";
        cout << "1. Create Account\n";
        cout << "2. Exit\n";
        cout << "3. Settings\n";
    }

    void ShowGameMenu() override
    {
        cout << "1. Start Game\n";
        cout << "2. Settings\n";
        cout << "3. Exit\n";
    }

    string EnterNickname() override { return "Enter your nickname: "; }
    string EnterLogin() override { return "Enter your login: "; }
    string EnterPassword() override { return "Enter your password: "; }
    string EnterBirthday() override { return "Enter your birthday (day month year): "; }

    string IncorrectLogin() override { return "Incorrect login!\n"; }
    string CorrectLogin() override { return "Login correct!\n"; }
    string IncorrectPassword() override { return "Password must start with a capital letter!\n"; }
    string LongPassword() override { return "Password must be no more than 9 characters!\n"; }
    string DigitPassword() override { return "Password must contain at least one digit!\n"; }
    string CorrectPassword() override { return "Password correct!\n"; }
    string IncorrectDate() override { return "Incorrect date!\n"; }
    string CorrectDate() override { return "Date correct!\n"; }
    string AccountCreated() override { return "Account created successfully!\n"; }

    string SettingsTitle() override { return "===== SETTINGS =====\n"; }
    string LanguageSettings() override { return "Language settings\n"; }
    string DifficultySettings() override { return "Difficulty"; }
    string Back() override { return "Back"; }
    string InvalidChoice() override { return "Invalid choice!\n"; }

    string Easy() override { return "Easy"; }
    string Medium() override { return "Medium"; }
    string Hard() override { return "Hard"; }
    string DifficultySelected() override { return "Difficulty selected!\n"; }

    string StartGame() override { return "Starting game...\n"; }
};

// ================= UKRAINIAN =================

class UkrainianLanguage : public Language
{
public:
    void ShowLanguage() override
    {
        cout << "Українська\n";
    }

    void ShowMenu() override
    {
        cout << "Вітаємо у грі Tetris!\n";
        cout << "1. Створити акаунт\n";
        cout << "2. Вийти\n";
        cout << "3. Налаштування\n";
    }

    void ShowGameMenu() override
    {
        cout << "1. Почати гру\n";
        cout << "2. Налаштування\n";
        cout << "3. Вийти\n";
    }

    string EnterNickname() override { return "Введіть свій нікнейм: "; }
    string EnterLogin() override { return "Введіть свій логін: "; }
    string EnterPassword() override { return "Введіть свій пароль: "; }
    string EnterBirthday() override { return "Введіть дату народження (день місяць рік): "; }

    string IncorrectLogin() override { return "Неправильний логін!\n"; }
    string CorrectLogin() override { return "Логін правильний!\n"; }
    string IncorrectPassword() override { return "Пароль повинен починатися з великої літери!\n"; }
    string LongPassword() override { return "Пароль повинен містити не більше 9 символів!\n"; }
    string DigitPassword() override { return "Пароль повинен містити хоча б одну цифру!\n"; }
    string CorrectPassword() override { return "Пароль правильний!\n"; }
    string IncorrectDate() override { return "Неправильна дата!\n"; }
    string CorrectDate() override { return "Дата правильна!\n"; }
    string AccountCreated() override { return "Акаунт успішно створено!\n"; }

    string SettingsTitle() override { return "===== НАЛАШТУВАННЯ =====\n"; }
    string LanguageSettings() override { return "Налаштування мови\n"; }
    string DifficultySettings() override { return "Складність"; }
    string Back() override { return "Назад"; }
    string InvalidChoice() override { return "Неправильний вибір!\n"; }

    string Easy() override { return "Легка"; }
    string Medium() override { return "Середня"; }
    string Hard() override { return "Важка"; }
    string DifficultySelected() override { return "Складність вибрана!\n"; }

    string StartGame() override { return "Гра починається...\n"; }
};

// ================= GERMAN =================

class GermanLanguage : public Language
{
public:
    void ShowLanguage() override
    {
        cout << "Deutsch\n";
    }

    void ShowMenu() override
    {
        cout << "Willkommen zum Tetris-Spiel!\n";
        cout << "1. Konto erstellen\n";
        cout << "2. Beenden\n";
        cout << "3. Einstellungen\n";
    }

    void ShowGameMenu() override
    {
        cout << "1. Spiel starten\n";
        cout << "2. Einstellungen\n";
        cout << "3. Beenden\n";
    }

    string EnterNickname() override { return "Geben Sie Ihren Spitznamen ein: "; }
    string EnterLogin() override { return "Geben Sie Ihren Login ein: "; }
    string EnterPassword() override { return "Geben Sie Ihr Passwort ein: "; }
    string EnterBirthday() override { return "Geben Sie Ihr Geburtsdatum ein (Tag Monat Jahr): "; }

    string IncorrectLogin() override { return "Falscher Login!\n"; }
    string CorrectLogin() override { return "Login korrekt!\n"; }
    string IncorrectPassword() override { return "Das Passwort muss mit einem Grossbuchstaben beginnen!\n"; }
    string LongPassword() override { return "Das Passwort darf hoechstens 9 Zeichen enthalten!\n"; }
    string DigitPassword() override { return "Das Passwort muss mindestens eine Zahl enthalten!\n"; }
    string CorrectPassword() override { return "Passwort korrekt!\n"; }
    string IncorrectDate() override { return "Falsches Datum!\n"; }
    string CorrectDate() override { return "Datum korrekt!\n"; }
    string AccountCreated() override { return "Konto erfolgreich erstellt!\n"; }

    string SettingsTitle() override { return "===== EINSTELLUNGEN =====\n"; }
    string LanguageSettings() override { return "Spracheinstellungen\n"; }
    string DifficultySettings() override { return "Schwierigkeit"; }
    string Back() override { return "Zuruck"; }
    string InvalidChoice() override { return "Ungueltige Auswahl!\n"; }

    string Easy() override { return "Einfach"; }
    string Medium() override { return "Mittel"; }
    string Hard() override { return "Schwer"; }
    string DifficultySelected() override { return "Schwierigkeit ausgewaehlt!\n"; }

    string StartGame() override { return "Spiel startet...\n"; }
};

// ================= POLISH =================

class PolishLanguage : public Language
{
public:
    void ShowLanguage() override
    {
        cout << "Polski\n";
    }

    void ShowMenu() override
    {
        cout << "Witamy w grze Tetris!\n";
        cout << "1. Utworz konto\n";
        cout << "2. Wyjscie\n";
        cout << "3. Ustawienia\n";
    }

    void ShowGameMenu() override
    {
        cout << "1. Rozpocznij gre\n";
        cout << "2. Ustawienia\n";
        cout << "3. Wyjscie\n";
    }

    string EnterNickname() override { return "Wpisz swoj pseudonim: "; }
    string EnterLogin() override { return "Wpisz swoj login: "; }
    string EnterPassword() override { return "Wpisz swoje haslo: "; }
    string EnterBirthday() override { return "Wpisz date urodzenia (dzien miesiac rok): "; }

    string IncorrectLogin() override { return "Nieprawidlowy login!\n"; }
    string CorrectLogin() override { return "Login poprawny!\n"; }
    string IncorrectPassword() override { return "Haslo musi zaczynac sie wielka litera!\n"; }
    string LongPassword() override { return "Haslo moze miec maksymalnie 9 znakow!\n"; }
    string DigitPassword() override { return "Haslo musi zawierac co najmniej jedna cyfre!\n"; }
    string CorrectPassword() override { return "Haslo poprawne!\n"; }
    string IncorrectDate() override { return "Nieprawidlowa data!\n"; }
    string CorrectDate() override { return "Data poprawna!\n"; }
    string AccountCreated() override { return "Konto zostalo utworzone!\n"; }

    string SettingsTitle() override { return "===== USTAWIENIA =====\n"; }
    string LanguageSettings() override { return "Ustawienia jezyka\n"; }
    string DifficultySettings() override { return "Poziom trudnosci"; }
    string Back() override { return "Powrot"; }
    string InvalidChoice() override { return "Nieprawidlowy wybor!\n"; }

    string Easy() override { return "Latwy"; }
    string Medium() override { return "Sredni"; }
    string Hard() override { return "Trudny"; }
    string DifficultySelected() override { return "Wybrano poziom trudnosci!\n"; }

    string StartGame() override { return "Gra sie rozpoczyna...\n"; }
};

// ================= BIRTHDAY =================

struct DataBirthday
{
    int day;
    int month;
    int year;
};

// ================= LEVEL =================

class Level
{
private:
    int difficulty;

public:
    Level()
    {
        difficulty = gameDifficulty;
    }

    void Difficulty(Language* language)
    {
        while (true)
        {
            cout << "\n===== " << language->DifficultySettings() << " =====\n";

            cout << "1. " << language->Easy() << endl;
            cout << "2. " << language->Medium() << endl;
            cout << "3. " << language->Hard() << endl;
            cout << "4. " << language->Back() << endl;

            string choice;
            cin >> choice;

            if (choice == "1")
            {
                difficulty = 1;
                gameDifficulty = 1;
                cout << language->DifficultySelected();
                break;
            }
            else if (choice == "2")
            {
                difficulty = 2;
                gameDifficulty = 2;
                cout << language->DifficultySelected();
                break;
            }
            else if (choice == "3")
            {
                difficulty = 3;
                gameDifficulty = 3;
                cout << language->DifficultySelected();
                break;
            }
            else if (choice == "4")
            {
                break;
            }
            else
            {
                cout << language->InvalidChoice();
            }
        }
    }
};

// ================= ACCOUNT =================

class AddAccount
{
private:
    string nikname;
    string login;
    string password;
    DataBirthday birthday;

public:
    AddAccount()
    {
        nikname = "no name";
        login = "no login";
        password = "no password";

        birthday.day = 0;
        birthday.month = 0;
        birthday.year = 0;
    }

    bool CreateAccount(Language* language)
    {
        while (true)
        {
            cout << language->EnterNickname();
            cin >> nikname;

            cout << language->EnterLogin();
            cin >> login;

            if (login.size() < 8 ||
                login.substr(login.size() - 8) != "@ukr.net")
            {
                cout << language->IncorrectLogin();
                continue;
            }
            else
            {
                cout << language->CorrectLogin();
            }

            cout << language->EnterPassword();
            cin >> password;

            if (password.empty() ||
                !isupper((unsigned char)password[0]))
            {
                cout << language->IncorrectPassword();
                continue;
            }

            if (password.size() > 9)
            {
                cout << language->LongPassword();
                continue;
            }

            if (password.find_first_of("0123456789") == string::npos)
            {
                cout << language->DigitPassword();
                continue;
            }
            else
            {
                cout << language->CorrectPassword();
            }

            cout << language->EnterBirthday();
            cin >> birthday.day >> birthday.month >> birthday.year;

            if (birthday.day < 1 || birthday.day > 31 ||
                birthday.month < 1 || birthday.month > 12 ||
                birthday.year < 1900 || birthday.year > 2026)
            {
                cout << language->IncorrectDate();
                continue;
            }
            else
            {
                cout << language->CorrectDate();
            }

            cout << endl;
            cout << language->AccountCreated();

            cout << "Nickname: " << nikname << endl;
            cout << "Login: " << login << endl;

            cout << "Birthday: "
                << birthday.day << "/"
                << birthday.month << "/"
                << birthday.year << endl;

            system("pause");

            return true;
        }
    }
};

// ================= GAME POLE =================

class PoleGame
{
private:
    int pole[HEIGHT][WIDTH];

public:
    PoleGame()
    {
        Clear();
    }

    void Clear()
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                pole[y][x] = 0;
            }
        }
    }

    int GetBlock(int x, int y)
    {
        if (x < 0 || x >= WIDTH || y >= HEIGHT)
        {
            return 1;
        }

        if (y < 0)
        {
            return 0;
        }

        return pole[y][x];
    }

    void SetBlock(int x, int y)
    {
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
        {
            pole[y][x] = 1;
        }
    }

    void ShowPole(Figure* figure, int score)
    {
        system("cls");

        cout << "             T E T R I S\n";
        cout << "       Score: " << score << endl;

        cout << "+--------------------+\n";

        for (int y = 0; y < HEIGHT; y++)
        {
            cout << "|";

            for (int x = 0; x < WIDTH; x++)
            {
                bool movingBlock = false;

                if (figure != nullptr)
                {
                    for (int i = 0; i < 4; i++)
                    {
                        if (figure->GetX() + figure->GetBlockX(i) == x &&
                            figure->GetY() + figure->GetBlockY(i) == y)
                        {
                            movingBlock = true;
                        }
                    }
                }

                if (movingBlock)
                {
                    cout << "[]";
                }
                else if (pole[y][x] == 1)
                {
                    cout << "##";
                }
                else
                {
                    cout << "  ";
                }
            }

            cout << "|\n";
        }

        cout << "+--------------------+\n";

        cout << "A - Left | D - Right | S - Down\n";
        cout << "W - Rotate | SPACE - Drop | Q - Menu\n";
    }

    int ClearLines()
    {
        int cleared = 0;

        for (int y = HEIGHT - 1; y >= 0; y--)
        {
            bool full = true;

            for (int x = 0; x < WIDTH; x++)
            {
                if (pole[y][x] == 0)
                {
                    full = false;
                    break;
                }
            }

            if (full)
            {
                cleared++;

                for (int row = y; row > 0; row--)
                {
                    for (int x = 0; x < WIDTH; x++)
                    {
                        pole[row][x] = pole[row - 1][x];
                    }
                }

                for (int x = 0; x < WIDTH; x++)
                {
                    pole[0][x] = 0;
                }

                y++;
            }
        }

        return cleared;
    }
};

// ================= CREATE FIGURE =================

Figure* CreateFigure(int type)
{
    if (type == 0)
    {
        return new IFigure(3, 0);
    }
    else if (type == 1)
    {
        return new OFigure(4, 0);
    }
    else if (type == 2)
    {
        return new TFigure(3, 0);
    }
    else if (type == 3)
    {
        return new LFigure(3, 0);
    }
    else if (type == 4)
    {
        return new JFigure(3, 0);
    }
    else if (type == 5)
    {
        return new SFigure(3, 0);
    }
    else
    {
        return new ZFigure(3, 0);
    }
}

// ================= CAN MOVE =================

bool CanMove(PoleGame& pole, Figure* figure,
    int moveX, int moveY, bool rotated = false)
{
    for (int i = 0; i < 4; i++)
    {
        int blockX = figure->GetBlockX(i);
        int blockY = figure->GetBlockY(i);

        if (rotated)
        {
            int oldX = blockX;

            blockX = -blockY;
            blockY = oldX;
        }

        int x = figure->GetX() + blockX + moveX;
        int y = figure->GetY() + blockY + moveY;

        if (pole.GetBlock(x, y) == 1)
        {
            return false;
        }
    }

    return true;
}

// ================= SAVE FIGURE =================

void SaveFigure(PoleGame& pole, Figure* figure)
{
    for (int i = 0; i < 4; i++)
    {
        int x = figure->GetX() + figure->GetBlockX(i);
        int y = figure->GetY() + figure->GetBlockY(i);

        pole.SetBlock(x, y);
    }
}

// ================= TETRIS =================

void StartTetris()
{
    srand((unsigned int)time(0));

    PoleGame pole;

    Figure* figure = CreateFigure(rand() % 7);

    int score = 0;
    int delay = 500;

    if (gameDifficulty == 1)
    {
        delay = 500;
    }
    else if (gameDifficulty == 2)
    {
        delay = 300;
    }
    else if (gameDifficulty == 3)
    {
        delay = 150;
    }

    bool gameOver = false;

    DWORD lastFall = GetTickCount();

    while (!gameOver)
    {
        pole.ShowPole(figure, score);

        if (_kbhit())
        {
            int key = _getch();

            if (key == 0 || key == 224)
            {
                key = _getch();
            }

            if (key == 'q' || key == 'Q')
            {
                break;
            }

            if (key == 'a' || key == 'A' || key == 75)
            {
                if (CanMove(pole, figure, -1, 0))
                {
                    figure->MoveLeft();
                }
            }

            else if (key == 'd' || key == 'D' || key == 77)
            {
                if (CanMove(pole, figure, 1, 0))
                {
                    figure->MoveRight();
                }
            }

            else if (key == 's' || key == 'S' || key == 80)
            {
                if (CanMove(pole, figure, 0, 1))
                {
                    figure->MoveDown();
                    score++;
                }
            }

            else if (key == 'w' || key == 'W' || key == 72)
            {
                if (CanMove(pole, figure, 0, 0, true))
                {
                    figure->Rotate();
                }
            }

            else if (key == ' ')
            {
                while (CanMove(pole, figure, 0, 1))
                {
                    figure->MoveDown();
                    score += 2;
                }

                lastFall = 0;
            }
        }

        if (GetTickCount() - lastFall >= (DWORD)delay)
        {
            lastFall = GetTickCount();

            if (CanMove(pole, figure, 0, 1))
            {
                figure->MoveDown();
            }
            else
            {
                SaveFigure(pole, figure);

                int lines = pole.ClearLines();

                if (lines == 1)
                {
                    score += 100;
                }
                else if (lines == 2)
                {
                    score += 300;
                }
                else if (lines == 3)
                {
                    score += 500;
                }
                else if (lines == 4)
                {
                    score += 800;
                }

                delete figure;

                figure = CreateFigure(rand() % 7);

                if (!CanMove(pole, figure, 0, 0))
                {
                    gameOver = true;
                }
            }
        }

        Sleep(10);
    }

    delete figure;

    system("cls");

    pole.ShowPole(nullptr, score);

    if (gameOver)
    {
        cout << "\nGAME OVER!\n";
    }
    else
    {
        cout << "\nGame stopped!\n";
    }

    cout << "Final score: " << score << endl;

    system("pause");
}

// ================= SETTINGS =================

void Settings(Language*& language)
{
    string choice;

    while (true)
    {
        system("cls");

        cout << language->SettingsTitle();

        cout << "1. " << language->LanguageSettings();
        cout << "2. " << language->DifficultySettings() << endl;
        cout << "3. " << language->Back() << endl;

        cin >> choice;

        if (choice == "1")
        {
            system("cls");

            cout << language->LanguageSettings();

            cout << "1. English\n";
            cout << "2. Ukrainian\n";
            cout << "3. German\n";
            cout << "4. Polish\n";

            cin >> choice;

            if (choice == "1")
            {
                delete language;
                language = new EnglishLanguage();
            }
            else if (choice == "2")
            {
                delete language;
                language = new UkrainianLanguage();
            }
            else if (choice == "3")
            {
                delete language;
                language = new GermanLanguage();
            }
            else if (choice == "4")
            {
                delete language;
                language = new PolishLanguage();
            }
            else
            {
                cout << language->InvalidChoice();
                system("pause");
                continue;
            }

            cout << "\n";
            language->ShowLanguage();

            system("pause");
        }

        else if (choice == "2")
        {
            system("cls");

            Level level;
            level.Difficulty(language);

            system("pause");
        }

        else if (choice == "3")
        {
            break;
        }

        else
        {
            cout << language->InvalidChoice();
            system("pause");
        }
    }
}

// ================= SHOW MENU =================

void ShowMenu(Language* language)
{
    cout << "========================== TETRIS ==========================\n";

    language->ShowMenu();
}

// ================= GAME MENU =================

void GameMenu(Language*& language)
{
    string choice;

    while (true)
    {
        system("cls");

        cout << "========================== TETRIS ==========================\n";

        language->ShowGameMenu();

        cout << "Choose: ";
        cin >> choice;

        if (choice == "1")
        {
            cout << language->StartGame();

            StartTetris();
        }

        else if (choice == "2")
        {
            Settings(language);
        }

        else if (choice == "3")
        {
            break;
        }

        else
        {
            cout << language->InvalidChoice();
            system("pause");
        }
    }
}

// ================= MAIN =================

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    AddAccount account;

    Language* language = new EnglishLanguage();

    string choice;
    bool accountCreated = false;

    while (!accountCreated)
    {
        system("cls");

        ShowMenu(language);

        cout << "Choose: ";
        cin >> choice;

        if (choice == "1")
        {
            accountCreated = account.CreateAccount(language);
        }

        else if (choice == "2")
        {
            cout << "Goodbye!";

            delete language;

            return 0;
        }

        else if (choice == "3")
        {
            Settings(language);
        }

        else
        {
            cout << language->InvalidChoice();
            system("pause");
        }
    }

    GameMenu(language);

    delete language;

    return 0;
}
