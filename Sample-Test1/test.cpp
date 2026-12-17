#include "pch.h"
#include <gtest/gtest.h>
#include <vector>
#include <climits>

// ======================= debit_09 (cod sursa) =======================
void logre(int valoare);   // functie externa, stub-uita mai jos

static int debit_09_element(int valoare, int prag) {
    int rezultat = valoare;
    if (valoare > prag) {
        rezultat = prag;
    }
    if (valoare < 0) {
        rezultat = -1;
    }
    return rezultat;
}

static int debit_09_agregat(const int* date, int n, int prag) {
    int j = 0;
    int total = 0;
    while (j < n) {
        int curent = debit_09_element(date[j], prag);
        if (curent > prag / 2) {
            total += curent;
        }
        j++;
    }
    return total;
}

int debit_09_proces(const int* date, int n) {
    const int prag = 75;
    int rezultat = 0;

    if (n < 0) {
        logre(-1);
        return -1;
    }
    if (n == 0) {
        logre(0);
        return -3;
    }
    if (date == 0) {
        return -2;
    }

    int suma = debit_09_agregat(date, n, prag);
    if (n != prag) {
        rezultat = suma / (prag - n);
    }
    if (rezultat > prag) {
        rezultat = prag;
    }
    logre(rezultat);
    return rezultat;
}

// ---------------- STUB pentru functia externa logre ----------------
static std::vector<int> g_log;
void logre(int valoare) { g_log.push_back(valoare); }

// ---------------- DRIVER (fixture) ----------------
class Debit09 : public ::testing::Test {
protected:
    void SetUp() override { g_log.clear(); }
};

// =====================================================================
//  debit_09_proces  (black-box, clase de echivalenta + boundary)
// =====================================================================

// ---- Clasa n < 0 (NEGATIVE) ----
TEST_F(Debit09, T01_NNegativ_DateValid) {
    int a[3] = { 1, 2, 3 };
    EXPECT_EQ(-1, debit_09_proces(a, -1));
    EXPECT_EQ(std::vector<int>{-1}, g_log);
}
TEST_F(Debit09, T02_NNegativ_DateNull_FaraCitire) {
    EXPECT_EQ(-1, debit_09_proces(nullptr, -5));
    EXPECT_EQ(1u, g_log.size());
}
TEST_F(Debit09, T03_NNegativ_IntMin) {
    int a[1] = { 1 };
    EXPECT_EQ(-1, debit_09_proces(a, INT_MIN));
    EXPECT_EQ(1u, g_log.size());
}

// ---- Clasa n == 0 ----
TEST_F(Debit09, T04_NZero_DateValid) {
    int a[1] = { 50 };
    EXPECT_EQ(-3, debit_09_proces(a, 0));
    EXPECT_EQ(std::vector<int>{0}, g_log);
}
TEST_F(Debit09, T05_NZero_DateNull_Intoarce_Minus3) {
    EXPECT_EQ(-3, debit_09_proces(nullptr, 0));
    EXPECT_EQ(std::vector<int>{0}, g_log);
}

// ---- Clasa n > 0, date nul (NEGATIVE) ----
TEST_F(Debit09, T06_NPozitiv_DateNull) {
    EXPECT_EQ(-2, debit_09_proces(nullptr, 1));
    EXPECT_TRUE(g_log.empty());
}

// ---- Clasa n > 0, date valid (POSITIVE) ----
TEST_F(Debit09, T07_Tipic_N2) {
    int a[2] = { 75, 75 };                      // suma=150, 150/(75-2)=2
    EXPECT_EQ(2, debit_09_proces(a, 2));
    EXPECT_EQ(std::vector<int>{2}, g_log);
}
TEST_F(Debit09, T08_Rezultat74_FaraLimitare) {
    std::vector<int> v(74, 0); v[0] = 74;     // suma=74, /1 = 74
    EXPECT_EQ(74, debit_09_proces(v.data(), 74));
    EXPECT_EQ(std::vector<int>{74}, g_log);
}
TEST_F(Debit09, T09_Rezultat75_Boundary) {
    std::vector<int> v(74, 0); v[0] = 75;
    EXPECT_EQ(75, debit_09_proces(v.data(), 74));
    EXPECT_EQ(std::vector<int>{75}, g_log);
}
TEST_F(Debit09, T10_Rezultat76_Limitat) {
    std::vector<int> v(74, 0); v[0] = 38; v[1] = 38;   // suma=76
    EXPECT_EQ(75, debit_09_proces(v.data(), 74));
    EXPECT_EQ(std::vector<int>{75}, g_log);
}
TEST_F(Debit09, T11_ToateElementelePestePrag) {
    std::vector<int> v(74, 100);              // fiecare->75, suma=5550
    EXPECT_EQ(75, debit_09_proces(v.data(), 74));
    EXPECT_EQ(std::vector<int>{75}, g_log);
}
TEST_F(Debit09, T12_UltimulIndex_FaraDepasire) {
    std::vector<int> v(75, 0); v[73] = 74; v[74] = 1000;
    EXPECT_EQ(74, debit_09_proces(v.data(), 74));
}
TEST_F(Debit09, T13_N_Egal_Prag_FaraImpartireLaZero) {
    std::vector<int> v(75, 50);
    EXPECT_EQ(0, debit_09_proces(v.data(), 75));
    EXPECT_EQ(std::vector<int>{0}, g_log);
}
TEST_F(Debit09, T14_N_PesteePrag_Zerouri) {
    std::vector<int> v(76, 0);
    EXPECT_EQ(0, debit_09_proces(v.data(), 76));
}
TEST_F(Debit09, T15_ElementeNegative_Consecvent) {
    int a[3] = { -5, -100, -1 };
    EXPECT_EQ(0, debit_09_proces(a, 3));
    EXPECT_EQ(std::vector<int>{0}, g_log);
}
// Documenteaza comportamentul real: pentru n > prag impartitorul e negativ
// (prag - n < 0), deci rezultatul iese negativ si nu e limitat.
TEST_F(Debit09, T16_DISCREPANTA_N_PesteePrag_RezultatNegativ) {
    std::vector<int> v(76, 100);              // fiecare->75, suma=5700, /(-1)
    EXPECT_EQ(-5700, debit_09_proces(v.data(), 76));
    EXPECT_EQ(std::vector<int>{-5700}, g_log);
}

// =====================================================================
//  debit_09_element  (driver direct, white-box)
// =====================================================================
TEST_F(Debit09, E01_ValoareEgalaCuPrag) { EXPECT_EQ(75, debit_09_element(75, 75)); }
TEST_F(Debit09, E02_ValoarePestePrag) { EXPECT_EQ(75, debit_09_element(76, 75)); }
TEST_F(Debit09, E03_Zero) { EXPECT_EQ(0, debit_09_element(0, 75)); }
TEST_F(Debit09, E04_MinusUnu) { EXPECT_EQ(-1, debit_09_element(-1, 75)); }
TEST_F(Debit09, E05_NegativMare) { EXPECT_EQ(-1, debit_09_element(-1000, 75)); }
TEST_F(Debit09, E06_ValoareNormala) { EXPECT_EQ(50, debit_09_element(50, 75)); }

// =====================================================================
//  debit_09_agregat  (driver direct, white-box)
// =====================================================================
TEST_F(Debit09, A01_NZero_PornireDeLaZero) {
    int a[1] = { 99 };
    EXPECT_EQ(0, debit_09_agregat(a, 0, 75));
}
TEST_F(Debit09, A02_SubPragulJumatate_NuSeAdauga) {
    int a[2] = { 10, 20 };
    EXPECT_EQ(0, debit_09_agregat(a, 2, 75));
}
TEST_F(Debit09, A03_Boundary_37_vs_38) {                     // prag/2 = 37, strict >
    int a[2] = { 37, 38 };
    EXPECT_EQ(38, debit_09_agregat(a, 2, 75));
}
TEST_F(Debit09, A04_ElementePesteprag_LimitatePrinElement) {
    int a[2] = { 100, 50 };
    EXPECT_EQ(125, debit_09_agregat(a, 2, 75));              // 75 + 50
}
TEST_F(Debit09, A05_ContorulAvanseazaCu1) {
    int a[3] = { 40, 40, 40 };
    EXPECT_EQ(120, debit_09_agregat(a, 3, 75));
}
// BUG-01 (R11): rezultatul trebuie limitat la prag; pentru n > prag
// impartitorul (prag - n) este negativ si rezultatul iese negativ.
TEST_F(Debit09, F01_BUG01_N76_RezultatTrebuieInInterval) {
    std::vector<int> v(76, 100);               // suma = 76 * 75 = 5700
    int r = debit_09_proces(v.data(), 76);
    EXPECT_GE(r, 0) << "rezultat negativ: " << r;   // real: -5700
    EXPECT_LE(r, 75);
}

TEST_F(Debit09, F02_BUG01_N77_LogulNuTrebuieSaPrimeascaNegativ) {
    std::vector<int> v(77, 100);               // suma = 5775, /(-2) = -2887
    debit_09_proces(v.data(), 77);
    ASSERT_EQ(1u, g_log.size());
    EXPECT_GE(g_log[0], 0) << "logre a primit " << g_log[0];
}

// BUG-02 (R10): rezultatul trebuie calculat din valoarea acumulata.
// Pentru n == prag ramura de calcul este sarita si rezultatul e mereu 0.
TEST_F(Debit09, F03_BUG02_N75_IgnoraDatele) {
    std::vector<int> v(75, 100);               // fiecare -> 75, suma = 5625
    EXPECT_EQ(75, debit_09_proces(v.data(), 75));    // real: 0
}

// BUG-03 (R10): adaugarea de elemente care contribuie cu 0 nu ar trebui
// sa schimbe rezultatul, dar impartitorul (prag - n) depinde de n.
TEST_F(Debit09, F04_BUG03_ZerouriSuplimentareSchimbaRezultatul) {
    int a[2] = { 75, 75 };                              // suma = 150, n = 2
    std::vector<int> b(70, 0); b[0] = 75; b[1] = 75; // suma = 150, n = 70
    int ra = debit_09_proces(a, 2);                   // 150 / 73 = 2
    int rb = debit_09_proces(b.data(), 70);           // 150 / 5  = 30
    EXPECT_EQ(ra, rb);                                // real: 2 != 30
}

// BUG-04 (R10/R11): rezultatul nu e monoton: cu cat se apropie n de prag
// valoarea creste, apoi cade brusc la 0 (n = prag) si devine negativa.
TEST_F(Debit09, F05_BUG04_SaltBrusc_N74_vs_N75) {
    std::vector<int> v74(74, 100), v75(75, 100);
    int r74 = debit_09_proces(v74.data(), 74);        // 75
    int r75 = debit_09_proces(v75.data(), 75);        // 0
    EXPECT_LE(r74, r75) << "r74=" << r74 << " r75=" << r75;
}