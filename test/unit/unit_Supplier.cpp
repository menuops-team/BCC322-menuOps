/**
 * @file unit_Supplier.cpp
 * @brief Implements the unit tests for Supplier.
 */

#include "unit_Supplier.h"

#include <cassert>
#include <string>

#include "Supplier.h"
#include "BurgerFactory.h"

using namespace std;

void UnitSupplierTests::unit_Supplier_constructor() {
    Supplier s = BurgerFactory::createSupplierValue(1, "Frigorifico Alfa", "12.345.678/0001-90",
               "contato@alfa.com", "Entrega em 48h");

    assert(s.id == 1);
    assert(s.name == "Frigorifico Alfa");
    assert(s.cnpj == "12.345.678/0001-90");
    assert(s.contact == "contato@alfa.com");
    assert(s.deliveryTerms == "Entrega em 48h");
}

void UnitSupplierTests::unit_Supplier_copyConstructor() {
    Supplier original = BurgerFactory::createSupplierValue(2, "Hortifruti Beta", "98.765.432/0001-10",
                      "beta@hortifruti.com", "Entrega semanal");
    original.active = false;

    Supplier copy = BurgerFactory::copySupplierValue(original);

    assert(copy.id == original.id);
    assert(copy.name == original.name);
    assert(copy.cnpj == original.cnpj);
    assert(copy.contact == original.contact);
    assert(copy.deliveryTerms == original.deliveryTerms);
    assert(copy.active == original.active);

    // A copia deve ser independente do original
    copy.name = "Outro Nome";
    copy.id = 99;
    assert(original.name == "Hortifruti Beta");
    assert(original.id == 2);
}

void UnitSupplierTests::unit_Supplier_operatorAssignment() {
    Supplier a = BurgerFactory::createSupplierValue(3, "Padaria Gama", "11.111.111/0001-11",
               "gama@padaria.com", "Entrega diaria");
    Supplier b = BurgerFactory::createSupplierValue(4, "Bebidas Delta", "22.222.222/0001-22",
               "delta@bebidas.com", "Entrega mensal");
    b.active = false;

    a = b;

    assert(a.id == 4);
    assert(a.name == "Bebidas Delta");
    assert(a.cnpj == "22.222.222/0001-22");
    assert(a.contact == "delta@bebidas.com");
    assert(a.deliveryTerms == "Entrega mensal");
    assert(a.active == false);

    // Independencia apos a atribuicao
    a.name = "Alterado";
    assert(b.name == "Bebidas Delta");

    // Auto-atribuicao nao deve corromper o objeto
    Supplier& ref = a;
    a = ref;
    assert(a.id == 4);
    assert(a.name == "Alterado");
    assert(a.cnpj == "22.222.222/0001-22");
}

void UnitSupplierTests::unit_Supplier_destructor() {
    // O destrutor e default; verifica destruicao via ponteiro de objeto
    // alocado dinamicamente (virtual), sem falhas.
    Supplier* s = BurgerFactory::createSupplier(5, "Temperos Epsilon", "33.333.333/0001-33",
                               "eps@temperos.com", "Retirada no local");
    assert(s->id == 5);
    delete s;

    // Destruicao ao sair de escopo
    {
        Supplier local = BurgerFactory::createSupplierValue(6, "Laticinios Zeta", "44.444.444/0001-44",
                       "zeta@laticinios.com", "Entrega em 24h");
        assert(local.id == 6);
    }
}

void UnitSupplierTests::unit_Supplier_isActive() {
    Supplier s = BurgerFactory::createSupplierValue(7, "Carnes Eta", "55.555.555/0001-55",
               "eta@carnes.com", "Entrega em 72h");

    s.active = true;
    assert(s.isActive() == true);

    s.active = false;
    assert(s.isActive() == false);
}

void UnitSupplierTests::unit_Supplier_setActive() {
    Supplier s = BurgerFactory::createSupplierValue(8, "Graos Theta", "66.666.666/0001-66",
               "theta@graos.com", "Entrega quinzenal");

    s.setActive(true);
    assert(s.active == true);

    s.setActive(false);
    assert(s.active == false);

    s.setActive(true);
    assert(s.active == true);
}

void UnitSupplierTests::unit_Supplier_getId() {
    Supplier s = BurgerFactory::createSupplierValue(9, "Molhos Iota", "77.777.777/0001-77",
               "iota@molhos.com", "Entrega em 48h");

    assert(s.getId() == s.id);
    assert(s.getId() == 9);

    s.id = 123;
    assert(s.getId() == 123);
}

void UnitSupplierTests::unit_Supplier_setId() {
    Supplier s = BurgerFactory::createSupplierValue(10, "Paes Kappa", "88.888.888/0001-88",
               "kappa@paes.com", "Entrega diaria");

    s.setId(42);
    assert(s.id == 42);

    s.setId(0);
    assert(s.id == 0);

    s.setId(-1);
    assert(s.id == -1);
}

void UnitSupplierTests::unit_Supplier_getName() {
    Supplier s = BurgerFactory::createSupplierValue(11, "Queijos Lambda", "99.999.999/0001-99",
               "lambda@queijos.com", "Entrega semanal");

    assert(s.getName() == s.name);
    assert(s.getName() == "Queijos Lambda");

    s.name = "Novo Nome";
    assert(s.getName() == "Novo Nome");
}

void UnitSupplierTests::unit_Supplier_setName() {
    Supplier s = BurgerFactory::createSupplierValue(12, "Nome Antigo", "10.101.010/0001-01",
               "mu@fornecedor.com", "Entrega em 48h");

    s.setName("Nome Novo");
    assert(s.name == "Nome Novo");

    s.setName("");
    assert(s.name.empty());
}

void UnitSupplierTests::unit_Supplier_getCnpj() {
    Supplier s = BurgerFactory::createSupplierValue(13, "Frutas Nu", "20.202.020/0001-02",
               "nu@frutas.com", "Entrega em 24h");

    assert(s.getCnpj() == s.cnpj);
    assert(s.getCnpj() == "20.202.020/0001-02");

    s.cnpj = "30.303.030/0001-03";
    assert(s.getCnpj() == "30.303.030/0001-03");
}

void UnitSupplierTests::unit_Supplier_setCnpj() {
    Supplier s = BurgerFactory::createSupplierValue(14, "Verduras Xi", "40.404.040/0001-04",
               "xi@verduras.com", "Entrega semanal");

    s.setCnpj("50.505.050/0001-05");
    assert(s.cnpj == "50.505.050/0001-05");

    s.setCnpj("");
    assert(s.cnpj.empty());
}

void UnitSupplierTests::unit_Supplier_getContact() {
    Supplier s = BurgerFactory::createSupplierValue(15, "Ovos Omicron", "60.606.060/0001-06",
               "omicron@ovos.com", "Entrega em 48h");

    assert(s.getContact() == s.contact);
    assert(s.getContact() == "omicron@ovos.com");

    s.contact = "(31) 99999-0000";
    assert(s.getContact() == "(31) 99999-0000");
}

void UnitSupplierTests::unit_Supplier_setContact() {
    Supplier s = BurgerFactory::createSupplierValue(16, "Oleos Pi", "70.707.070/0001-07",
               "pi@oleos.com", "Entrega mensal");

    s.setContact("novo@oleos.com");
    assert(s.contact == "novo@oleos.com");

    s.setContact("");
    assert(s.contact.empty());
}

void UnitSupplierTests::unit_Supplier_getDeliveryTerms() {
    Supplier s = BurgerFactory::createSupplierValue(17, "Embalagens Rho", "80.808.080/0001-08",
               "rho@embalagens.com", "Frete por conta do comprador");

    assert(s.getDeliveryTerms() == s.deliveryTerms);
    assert(s.getDeliveryTerms() == "Frete por conta do comprador");

    s.deliveryTerms = "Frete gratis";
    assert(s.getDeliveryTerms() == "Frete gratis");
}

void UnitSupplierTests::unit_Supplier_setDeliveryTerms() {
    Supplier s = BurgerFactory::createSupplierValue(18, "Descartaveis Sigma", "90.909.090/0001-09",
               "sigma@descartaveis.com", "Entrega em 72h");

    s.setDeliveryTerms("Entrega expressa");
    assert(s.deliveryTerms == "Entrega expressa");

    s.setDeliveryTerms("");
    assert(s.deliveryTerms.empty());
}

void run_unit_test_Supplier() {
    UnitSupplierTests::unit_Supplier_constructor();
    UnitSupplierTests::unit_Supplier_copyConstructor();
    UnitSupplierTests::unit_Supplier_operatorAssignment();
    UnitSupplierTests::unit_Supplier_destructor();
    UnitSupplierTests::unit_Supplier_isActive();
    UnitSupplierTests::unit_Supplier_setActive();
    UnitSupplierTests::unit_Supplier_getId();
    UnitSupplierTests::unit_Supplier_setId();
    UnitSupplierTests::unit_Supplier_getName();
    UnitSupplierTests::unit_Supplier_setName();
    UnitSupplierTests::unit_Supplier_getCnpj();
    UnitSupplierTests::unit_Supplier_setCnpj();
    UnitSupplierTests::unit_Supplier_getContact();
    UnitSupplierTests::unit_Supplier_setContact();
    UnitSupplierTests::unit_Supplier_getDeliveryTerms();
    UnitSupplierTests::unit_Supplier_setDeliveryTerms();
}
