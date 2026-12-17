#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <utility>

using namespace std;

struct Tugun {
    string nom;
    Tugun* keyingi;
    Tugun* oldingi;

    explicit Tugun(const string& n) : nom(n), keyingi(nullptr), oldingi(nullptr) {}
};

class Pleylist {
private:
    Tugun* bosh;
    Tugun* joriy;
    int hajm;

public:
    Pleylist() : bosh(nullptr), joriy(nullptr), hajm(0) {}

    ~Pleylist() {
        while (hajm > 0) {
            Tugun* vaqtincha = bosh;
            bosh = bosh->keyingi;
            delete vaqtincha;
            hajm--;
        }
    }
    
    void qosh(const string& nom) {
        Tugun* yangi = new Tugun(nom);
        if (bosh == nullptr) {
            bosh = joriy = yangi;
            yangi->keyingi = yangi;
            yangi->oldingi = yangi;
        } else {
            Tugun* oxiri = bosh->oldingi;
            oxiri->keyingi = yangi;
            yangi->oldingi = oxiri;
            yangi->keyingi = bosh;
            bosh->oldingi = yangi;
        }
        hajm++;
        cout << "[+] Qo'shildi: " << nom << "\n";
    }

    void keyingi() {
        if (joriy == nullptr) {
            cout << "[!] Pleylist bo'sh.\n";
            return;
        }
        joriy = joriy->keyingi;
        cout << ">> Joriy trek: " << joriy->nom << "\n";
    }

    void oldingi() {
        if (joriy == nullptr) {
            cout << "[!] Pleylist bo'sh.\n";
            return;
        }
        joriy = joriy->oldingi;
        cout << "<< Joriy trek: " << joriy->nom << "\n";
    }

    void ochir(const string& nom) {
        if (bosh == nullptr) {
            cout << "[!] Pleylist bo'sh.\n";
            return;
        }

        Tugun* p = bosh;
        bool topildi = false;
        for (int i = 0; i < hajm; ++i) {
            if (p->nom == nom) {
                topildi = true;
                break;
            }
            p = p->keyingi;
        }

        if (!topildi) {
            cout << "[!] Trek topilmadi: " << nom << "\n";
            return;
        }

        if (hajm == 1) {
            delete p;
            bosh = nullptr;
            joriy = nullptr;
            hajm = 0;
        } else {
            p->oldingi->keyingi = p->keyingi;
            p->keyingi->oldingi = p->oldingi;

            if (p == bosh) {
                bosh = p->keyingi;
            }
            if (p == joriy) {
                joriy = p->keyingi;
            }

            delete p;
            hajm--;
        }

        cout << "[-] O'chirildi: " << nom << "\n";
        if (joriy != nullptr) {
            cout << "    Joriy trek: " << joriy->nom << "\n";
        } else {
            cout << "    Pleylist bo'shab qoldi.\n";
        }
    }

    void aralashtir(unsigned int urug = 42) {
        if (hajm <= 1) {
            cout << "[!] Aralashtirish uchun kamida 2 ta trek kerak.\n";
            return;
        }

        vector<Tugun*> tugunlar;
        tugunlar.reserve(hajm);
        Tugun* p = bosh;
        for (int i = 0; i < hajm; ++i) {
            tugunlar.push_back(p);
            p = p->keyingi;
        }

        mt19937 rng(urug);
        for (int i = hajm - 1; i > 0; --i) {
            int j = rng() % (i + 1);
            swap(tugunlar[i], tugunlar[j]);
        }

        for (int i = 0; i < hajm; ++i) {
            tugunlar[i]->keyingi = tugunlar[(i + 1) % hajm];
            tugunlar[i]->oldingi = tugunlar[(i - 1 + hajm) % hajm];
        }

        bosh = tugunlar[0];
        cout << "[~] Pleylist aralashtirildi (joriy trek saqlandi: " << joriy->nom << ").\n";
    }

    void korsat() const {
        if (bosh == nullptr) {
            cout << "[Pleylist bo'sh]\n";
            return;
        }

        cout << "\n--- Pleylist (" << hajm << " ta trek) ---\n";
        Tugun* p = bosh;
        for (int i = 0; i < hajm; ++i) {
            if (p == joriy) {
                cout << "> " << p->nom << "\n";
            } else {
                cout << "  " << p->nom << "\n";
            }
            p = p->keyingi;
        }
        cout << "---------------------------\n";
    }
};

void menyuKorsat() {
    cout << "\n=== MUSIQA PLEYER PLEYLISTI ===\n"
         << "1. Trek qo'shish (qosh)\n"
         << "2. Keyingi trek (keyingi)\n"
         << "3. Oldingi trek (oldingi)\n"
         << "4. Trekni o'chirish (ochir)\n"
         << "5. Aralashtirish (aralashtir)\n"
         << "6. Pleylistni ko'rish (korsat)\n"
         << "0. Chiqish\n"
         << "Tanlov: ";
}

int main() {
    Pleylist p;
    int tanlov;
    string nom;

    while (true) {
        menyuKorsat();
        if (!(cin >> tanlov)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Faqat raqam kiriting.\n";
            continue;
        }
        cin.ignore(10000, '\n');

        switch (tanlov) {
            case 1:
                cout << "Trek nomi: ";
                getline(cin, nom);
                if (!nom.empty()) p.qosh(nom);
                break;
            case 2:
                p.keyingi();
                break;
            case 3:
                p.oldingi();
                break;
            case 4:
                cout << "O'chiriladigan trek nomi: ";
                getline(cin, nom);
                p.ochir(nom);
                break;
            case 5:
                p.aralashtir(42);
                break;
            case 6:
                p.korsat();
                break;
            case 0:
                cout << "Dastur tugatildi.\n";
                return 0;
            default:
                cout << "[!] Noto'g'ri tanlov.\n";
        }
    }
}