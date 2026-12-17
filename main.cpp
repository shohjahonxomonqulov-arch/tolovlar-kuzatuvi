#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

struct Tolov {
    string nomi;
    long long summa;
    bool tolangan;
};

long long sonOqi(const string& xabar, bool oraliqTekshir = false, long long minVal = 0, long long maxVal = 0) {
    cout << xabar;
    string kirish;
    if (!getline(cin, kirish)) {
        throw runtime_error("__EOF__");
    }

    size_t start = kirish.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        throw invalid_argument("Son kiriting!");
    }
    size_t end = kirish.find_last_not_of(" \t\r\n");
    kirish = kirish.substr(start, end - start + 1);

    size_t pos = 0;
    long long qiymat = 0;
    try {
        qiymat = stoll(kirish, &pos);
    } catch (...) {
        throw invalid_argument("Son kiriting!");
    }

    if (pos != kirish.length()) {
        throw invalid_argument("Son kiriting!");
    }

    if (oraliqTekshir && (qiymat < minVal || qiymat > maxVal)) {
        throw out_of_range("Son " + to_string(minVal) + " dan " + to_string(maxVal) + " gacha bo'lishi kerak!");
    }

    return qiymat;
}

void qosh(vector<Tolov>& tolovlar) {
    cout << "To'lov nomi: ";
    string nomi;
    if (!getline(cin, nomi)) {
        throw runtime_error("__EOF__");
    }

    long long summa = sonOqi("Summa (so'm): ");
    if (summa <= 0) {
        throw invalid_argument("Summa musbat son bo'lishi kerak!");
    }

    tolovlar.push_back({nomi, summa, false});
    cout << "To'lov qo'shildi (raqami: " << tolovlar.size() << ")." << endl;
}

void royxat(const vector<Tolov>& tolovlar) {
    if (tolovlar.empty()) {
        cout << "To'lovlar yo'q" << endl;
        return;
    }

    for (size_t i = 0; i < tolovlar.size(); i++) {
        cout << (i + 1) << ". " << tolovlar[i].nomi << " - " << tolovlar[i].summa << " so'm "
             << (tolovlar[i].tolangan ? "[TO'LANGAN]" : "[KUTILMOQDA]") << endl;
    }
}

void belgilash(vector<Tolov>& tolovlar) {
    long long raqam = sonOqi("To'lov raqami: ");

    if (raqam < 1 || raqam > static_cast<long long>(tolovlar.size())) {
        throw out_of_range("Bunday to'lov raqami yo'q!");
    }

    size_t indeks = static_cast<size_t>(raqam - 1);
    if (tolovlar[indeks].tolangan) {
        throw logic_error("Bu to'lov allaqachon to'langan!");
    }

    tolovlar[indeks].tolangan = true;
    cout << "To'langan deb belgilandi." << endl;
}

void hisobot(const vector<Tolov>& tolovlar) {
    long long tolanganSumma = 0;
    long long qarzSumma = 0;

    for (const auto& t : tolovlar) {
        if (t.tolangan) {
            tolanganSumma += t.summa;
        } else {
            qarzSumma += t.summa;
        }
    }

    cout << "To'langan: " << tolanganSumma << " so'm" << endl;
    cout << "Qarz (kutilmoqda): " << qarzSumma << " so'm" << endl;
}

int main() {
    vector<Tolov> tolovlar;

    while (true) {
        cout << "\n1 Qo'shish · 2 Ro'yxat · 3 To'landi deb belgilash · 4 Hisobot · 0 Chiqish\n";
        try {
            long long tanlov = sonOqi("Tanlang: ", true, 0, 4);

            if (tanlov == 0) {
                break;
            } else if (tanlov == 1) {
                qosh(tolovlar);
            } else if (tanlov == 2) {
                royxat(tolovlar);
            } else if (tanlov == 3) {
                belgilash(tolovlar);
            } else if (tanlov == 4) {
                hisobot(tolovlar);
            }
        } catch (const runtime_error& e) {
            if (string(e.what()) == "__EOF__") {
                break;
            }
            cout << "Xato: " << e.what() << endl;
        } catch (const exception& e) {
            cout << "Xato: " << e.what() << endl;
        }
    }

    return 0;
}
