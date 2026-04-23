#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class IBilet {
public:
    virtual double calculeazaDurata() const = 0;
    virtual double calculeazaCost() const = 0;
    virtual void afisare() const = 0;
    virtual ~IBilet() {}
};

class Bilet : public IBilet {
protected:
    string numar, start, stop;

public:
    Bilet(string n, string s, string f) {
        numar = n;
        start = s;
        stop = f;
    }

    int inMinute(string ora) const {
        int h = stoi(ora.substr(0, 2));
        int m = stoi(ora.substr(3, 2));
        return h * 60 + m;
    }

    double calculeazaDurata() const override {
        return (inMinute(stop) - inMinute(start)) / 60.0;
    }

    virtual string tip() const = 0;

    void afisare() const override {
        cout << tip() << " | " << numar
             << " | Durata: " << calculeazaDurata()
             << " ore | Cost: " << calculeazaCost() << " lei\n";
    }
};


class BiletStandard : public Bilet {
public:
    BiletStandard(string n, string s, string f) : Bilet(n, s, f) {}

    double calculeazaCost() const override {
        return calculeazaDurata() * 2;
    }

    string tip() const override {
        return "BiletStandard";
    }
};

class Abonament : public Bilet {
public:
    Abonament(string n, string s, string f) : Bilet(n, s, f) {}

    double calculeazaCost() const override {
        return 50;
    }

    string tip() const override {
        return "Abonament";
    }
};

class BiletReducere : public Bilet {
public:
    BiletReducere(string n, string s, string f) : Bilet(n, s, f) {}

    double calculeazaCost() const override {
        return calculeazaDurata() * 1;
    }

    string tip() const override {
        return "BiletReducere";
    }
};

class BiletTuristic : public Bilet {
public:
    BiletTuristic(string n, string s, string f) : Bilet(n, s, f) {}

    double calculeazaCost() const override {
        return 10;
    }

    string tip() const override {
        return "BiletTuristic";
    }
};

int main() {
    ifstream fin("bilete.txt");

    if (!fin) {
        cout << "Eroare fisier!\n";
        return 1;
    }

    vector<IBilet*> bilete;

    string tip, numar, start, stop;

    while (fin >> tip >> numar >> start >> stop) {
        if (tip == "BiletStandard")
            bilete.push_back(new BiletStandard(numar, start, stop));
        else if (tip == "Abonament")
            bilete.push_back(new Abonament(numar, start, stop));
        else if (tip == "BiletReducere")
            bilete.push_back(new BiletReducere(numar, start, stop));
        else if (tip == "BiletTuristic")
            bilete.push_back(new BiletTuristic(numar, start, stop));
    }

    cout << "=== LISTA BILETE ===\n";

    for (auto b : bilete) {
        b->afisare();
    }

    for (auto b : bilete) {
        delete b;
    }

    fin.close();
    return 0;
}