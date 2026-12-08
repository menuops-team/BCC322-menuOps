/**
 * @file unit_Supplier.cpp
 * @brief Implements the unit tests for Supplier.
 */

#include "unit_Supplier.h"

#include <cassert>
#include <string>

#include "Supplier.h"
#include "BurgerFactory.h"
#include "bodies/DateBody.h"
#include "bodies/BatchBody.h"
#include "bodies/ResourceBody.h"
#include "bodies/SupplierBody.h"
#include "bodies/CopyOnWrite.h"
#include "bodies/ShipmentBody.h"
#include "bodies/ShelfLifeTableBody.h"
#include "bodies/InventoryBody.h"
#include "bodies/BurgerStoreBody.h"
#include "bodies/ResourceBatchServiceBody.h"


using namespace std;

void UnitSupplierTests::unit_Supplier_constructor() {
    Supplier s = BurgerFactory::createSupplierValue(1, "Frigorifico Alfa", "12.345.678/0001-90",
               "contato@alfa.com", "Entrega em 48h");

    assert(s.pImpl_->id == 1);
    assert(s.pImpl_->name == "Frigorifico Alfa");
    assert(s.pImpl_->cnpj == "12.345.678/0001-90");
    assert(s.pImpl_->contact == "contato@alfa.com");
    assert(s.pImpl_->deliveryTerms == "Entrega em 48h");
}

void UnitSupplierTests::unit_Supplier_copyConstructor() {
    Supplier original = BurgerFactory::createSupplierValue(2, "Hortifruti Beta", "98.765.432/0001-10",
                      "beta@hortifruti.com", "Entrega semanal");
    makeUnique(original.pImpl_);
    original.pImpl_->active = false;

    Supplier copy = BurgerFactory::copySupplierValue(original);

    assert(copy.pImpl_->id == original.pImpl_->id);
    assert(copy.pImpl_->name == original.pImpl_->name);
    assert(copy.pImpl_->cnpj == original.pImpl_->cnpj);
    assert(copy.pImpl_->contact == original.pImpl_->contact);
    assert(copy.pImpl_->deliveryTerms == original.pImpl_->deliveryTerms);
    assert(copy.pImpl_->active == original.pImpl_->active);

    // A copia deve ser independente do original
    makeUnique(copy.pImpl_);
    copy.pImpl_->name = "Outro Nome";
    makeUnique(copy.pImpl_);
    copy.pImpl_->id = 99;
    assert(original.pImpl_->name == "Hortifruti Beta");
    assert(original.pImpl_->id == 2);
}

void UnitSupplierTests::unit_Supplier_operatorAssignment() {
    Supplier a = BurgerFactory::createSupplierValue(3, "Padaria Gama", "11.111.111/0001-11",
               "gama@padaria.com", "Entrega diaria");
    Supplier b = BurgerFactory::createSupplierValue(4, "Bebidas Delta", "22.222.222/0001-22",
               "delta@bebidas.com", "Entrega mensal");
    makeUnique(b.pImpl_);
    b.pImpl_->active = false;

    a = b;

    assert(a.pImpl_->id == 4);
    assert(a.pImpl_->name == "Bebidas Delta");
    assert(a.pImpl_->cnpj == "22.222.222/0001-22");
    assert(a.pImpl_->contact == "delta@bebidas.com");
    assert(a.pImpl_->deliveryTerms == "Entrega mensal");
    assert(a.pImpl_->active == false);

    // Independencia apos a atribuicao
    makeUnique(a.pImpl_);
    a.pImpl_->name = "Alterado";
    assert(b.pImpl_->name == "Bebidas Delta");

    // Auto-atribuicao nao deve corromper o objeto
    Supplier& ref = a;
    a = ref;
    assert(a.pImpl_->id == 4);
    assert(a.pImpl_->name == "Alterado");
    assert(a.pImpl_->cnpj == "22.222.222/0001-22");
}

void UnitSupplierTests::unit_Supplier_destructor() {
    // O destrutor e default; verifica destruicao via ponteiro de objeto
    // alocado dinamicamente (virtual), sem falhas.
    Supplier* s = BurgerFactory::createSupplier(5, "Temperos Epsilon", "33.333.333/0001-33",
                               "eps@temperos.com", "Retirada no local");
    assert(s->pImpl_->id == 5);
    delete s;

    // Destruicao ao sair de escopo
    {
        Supplier local = BurgerFactory::createSupplierValue(6, "Laticinios Zeta", "44.444.444/0001-44",
                       "zeta@laticinios.com", "Entrega em 24h");
        assert(local.pImpl_->id == 6);
    }
}

void UnitSupplierTests::unit_Supplier_isActive() {
    Supplier s = BurgerFactory::createSupplierValue(7, "Carnes Eta", "55.555.555/0001-55",
               "eta@carnes.com", "Entrega em 72h");

    makeUnique(s.pImpl_);
    s.pImpl_->active = true;
    assert(s.isActive() == true);

    makeUnique(s.pImpl_);
    s.pImpl_->active = false;
    assert(s.isActive() == false);
}

void UnitSupplierTests::unit_Supplier_setActive() {
    Supplier s = BurgerFactory::createSupplierValue(8, "Graos Theta", "66.666.666/0001-66",
               "theta@graos.com", "Entrega quinzenal");

    s.setActive(true);
    assert(s.pImpl_->active == true);

    s.setActive(false);
    assert(s.pImpl_->active == false);

    s.setActive(true);
    assert(s.pImpl_->active == true);
}

void UnitSupplierTests::unit_Supplier_getId() {
    Supplier s = BurgerFactory::createSupplierValue(9, "Molhos Iota", "77.777.777/0001-77",
               "iota@molhos.com", "Entrega em 48h");

    assert(s.getId() == s.pImpl_->id);
    assert(s.getId() == 9);

    makeUnique(s.pImpl_);
    s.pImpl_->id = 123;
    assert(s.getId() == 123);
}

void UnitSupplierTests::unit_Supplier_setId() {
    Supplier s = BurgerFactory::createSupplierValue(10, "Paes Kappa", "88.888.888/0001-88",
               "kappa@paes.com", "Entrega diaria");

    s.setId(42);
    assert(s.pImpl_->id == 42);

    s.setId(0);
    assert(s.pImpl_->id == 0);

    s.setId(-1);
    assert(s.pImpl_->id == -1);
}

void UnitSupplierTests::unit_Supplier_getName() {
    Supplier s = BurgerFactory::createSupplierValue(11, "Queijos Lambda", "99.999.999/0001-99",
               "lambda@queijos.com", "Entrega semanal");

    assert(s.getName() == s.pImpl_->name);
    assert(s.getName() == "Queijos Lambda");

    makeUnique(s.pImpl_);
    s.pImpl_->name = "Novo Nome";
    assert(s.getName() == "Novo Nome");
}

void UnitSupplierTests::unit_Supplier_setName() {
    Supplier s = BurgerFactory::createSupplierValue(12, "Nome Antigo", "10.101.010/0001-01",
               "mu@fornecedor.com", "Entrega em 48h");

    s.setName("Nome Novo");
    assert(s.pImpl_->name == "Nome Novo");

    s.setName("");
    assert(s.pImpl_->name.empty());
}

void UnitSupplierTests::unit_Supplier_getCnpj() {
    Supplier s = BurgerFactory::createSupplierValue(13, "Frutas Nu", "20.202.020/0001-02",
               "nu@frutas.com", "Entrega em 24h");

    assert(s.getCnpj() == s.pImpl_->cnpj);
    assert(s.getCnpj() == "20.202.020/0001-02");

    makeUnique(s.pImpl_);
    s.pImpl_->cnpj = "30.303.030/0001-03";
    assert(s.getCnpj() == "30.303.030/0001-03");
}

void UnitSupplierTests::unit_Supplier_setCnpj() {
    Supplier s = BurgerFactory::createSupplierValue(14, "Verduras Xi", "40.404.040/0001-04",
               "xi@verduras.com", "Entrega semanal");

    s.setCnpj("50.505.050/0001-05");
    assert(s.pImpl_->cnpj == "50.505.050/0001-05");

    s.setCnpj("");
    assert(s.pImpl_->cnpj.empty());
}

void UnitSupplierTests::unit_Supplier_getContact() {
    Supplier s = BurgerFactory::createSupplierValue(15, "Ovos Omicron", "60.606.060/0001-06",
               "omicron@ovos.com", "Entrega em 48h");

    assert(s.getContact() == s.pImpl_->contact);
    assert(s.getContact() == "omicron@ovos.com");

    makeUnique(s.pImpl_);
    s.pImpl_->contact = "(31) 99999-0000";
    assert(s.getContact() == "(31) 99999-0000");
}

void UnitSupplierTests::unit_Supplier_setContact() {
    Supplier s = BurgerFactory::createSupplierValue(16, "Oleos Pi", "70.707.070/0001-07",
               "pi@oleos.com", "Entrega mensal");

    s.setContact("novo@oleos.com");
    assert(s.pImpl_->contact == "novo@oleos.com");

    s.setContact("");
    assert(s.pImpl_->contact.empty());
}

void UnitSupplierTests::unit_Supplier_getDeliveryTerms() {
    Supplier s = BurgerFactory::createSupplierValue(17, "Embalagens Rho", "80.808.080/0001-08",
               "rho@embalagens.com", "Frete por conta do comprador");

    assert(s.getDeliveryTerms() == s.pImpl_->deliveryTerms);
    assert(s.getDeliveryTerms() == "Frete por conta do comprador");

    makeUnique(s.pImpl_);
    s.pImpl_->deliveryTerms = "Frete gratis";
    assert(s.getDeliveryTerms() == "Frete gratis");
}

void UnitSupplierTests::unit_Supplier_setDeliveryTerms() {
    Supplier s = BurgerFactory::createSupplierValue(18, "Descartaveis Sigma", "90.909.090/0001-09",
               "sigma@descartaveis.com", "Entrega em 72h");

    s.setDeliveryTerms("Entrega expressa");
    assert(s.pImpl_->deliveryTerms == "Entrega expressa");

    s.setDeliveryTerms("");
    assert(s.pImpl_->deliveryTerms.empty());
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
