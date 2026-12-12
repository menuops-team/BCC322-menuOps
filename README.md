# MenuOps

> Sistema de gestão de fichas técnicas, cálculo automático de CMV e precificação dinâmica para hamburgueria artesanal.

Trabalho da disciplina **BCC322 – Engenharia de Software I** (DECOM/UFOP), implementado a partir do Documento de Especificação de Requisitos MenuOps v1.2 (TerraLAB, 2026).

O controle financeiro e a precificação do cardápio da hamburgueria (cerca de 35 itens entre hambúrgueres e porções) hoje são feitos de forma manual: fichas técnicas guardadas de cabeça ou em cadernos, sem mensuração imediata do impacto de reajustes de insumos críticos no CMV. Como boa parte dos insumos é perecível e ninguém sabe a quanto tempo eles estão guardados, o insumo mais novo acaba sendo usado primeiro, fazendo com que o mais antigo estraga sem registro, e o custo real de cada prato fica maior do que a ficha técnica indica.

O MenuOps automatiza esse ciclo: a entrega do fornecedor é registrada como lote (preço, quantidade, data, validade estimada); o sistema reavalia diariamente os lotes (o que consumir com prioridade, o que está impróprio); a ficha técnica de cada prato é combinada com os preços dos lotes efetivamente usados, rateando as perdas, apresentando o **CMV teórico** e o **CMV real**, e o preço de venda é sugerido a partir da margem alvo, com um **farol de margem** (verde/amarelo/vermelho) apontando os pratos que exigem reajuste. O produto organiza-se nos módulos **MenuEstoque** (recebimento e controle de lotes) e **MenuWeb** (cadastros, fichas técnicas, CMV, painel e relatórios), com acesso por perfil (Estoquista, Chef de Cozinha, Gestor/Dono, Administrador do Sistema).

Para a especificação completa de requisitos, atores, serviços e critérios de aceitação, consulte o [DER](doc/DER_menuOPS.pdf).

## Instalação

Pré-requisitos para o desktop e o teste de persistência: CMake, SQLite 3.35 ou mais recente com os arquivos de desenvolvimento e compilador C++17. O desktop também precisa de Qt 6 Widgets. Os alvos unitário e funcional do Makefile usam GNU `make` e `g++`.

OS X & Linux:

```sh
# Debian/Ubuntu
sudo apt install g++ make git cmake ninja-build qt6-base-dev libsqlite3-dev
# Fedora/RHEL
sudo dnf install gcc-c++ make git cmake ninja-build qt6-qtbase-devel sqlite-devel
git clone https://github.com/yuri4417/BCC322_menuOPS
make build
```

Windows:

```sh
# Instale Qt 6 (Widgets + MinGW compatível), CMake, GNU make e SQLite.
# Use um terminal com essas ferramentas disponíveis no PATH:
git clone https://github.com/yuri4417/BCC322_menuOPS
make build
```

## Aplicação Qt e camadas

A aplicação desktop usa Qt 6 Widgets e o framework `menuops_core` permanece independente de Qt. Para compilar e iniciar o desktop:

```sh
cmake -S . -B build
cmake --build build
./build/menuops
```

No Windows, execute `build/menuops.exe` (ou `build/Debug/menuops.exe`, conforme o gerador). Para compilar apenas a camada de negócio sem Qt:

```sh
cmake -S . -B build-core -DMENUOPS_BUILD_DESKTOP=OFF
cmake --build build-core --target LN
```

O código está separado em `src/presentation/qt/`, `src/domain/`, `src/application/` e `src/persistence/`. `app/main.cpp` compõe os serviços e injeta as portas de comando e consulta na janela. A interface permite cadastrar recursos e fornecedores, registrar e conferir remessas, configurar validades e consultar/priorizar lotes. A ordenação da prioridade é uma política injetável por `IBatchOrderingPolicy`: o aplicativo padrão usa FEFO, e uma implementação que integre o framework pode fornecer qualquer critério, desde que seu comparador satisfaça os requisitos de ordenação de `std::sort`. A página Relatórios apresenta desempenho e taxa de aceitação por fornecedor, ranking por valor comprado e comparação de preços por recurso, com destaque para o fornecedor mais barato. Em Recebimentos, informe o preço de compra por unidade declarada de cada item. O SQLite guarda esse preço na remessa e no lote aberto a partir do item. Itens de remessas gravadas antes desse campo recebem o valor inicial zero. O aplicativo cria `menuops.sqlite3` na pasta local de dados do MenuOps (normalmente `~/.local/share/MenuOps/` no Linux) e garante as tabelas do [esquema inicial](db/migrations/001_create_schema.sql) ao abrir o banco. A Visão geral permanece como espaço reservado.

## Exemplo de uso

Compilar a aplicação:

```sh
make build
make run
```

Rodar as suítes de teste:

```sh
make run_unit
make run_func
make run_db
```

Gerar a biblioteca dinâmica e o executável vinculado a ela:

```sh
make build_dll_app
```

Limpar os binários gerados:

```sh
make clean
```

## Configuração para Desenvolvimento

Instale as dependências de desenvolvimento (`g++`, `make`, `git` — ver seção de instalação) e use os alvos do `Makefile` para compilar e testar, nas plataformas Linux e Windows (via Git Bash/MSYS2):

```sh
make build       # configura e compila o aplicativo desktop Qt com CMake
make run         # compila e executa o aplicativo desktop Qt
make run_unit    # compila e executa os testes unitários (test/unit)
make run_func    # compila e executa os testes funcionais (test/func)
make run_db      # executa o teste de integração do SQLite com CTest
make build_o     # gera os objetos bin/*.o
make build_a     # gera a biblioteca estática bin/app.a
make build_dll   # gera LN, DA e GUI (.dll ou .so) e o executável em build/
make clean       # remove os binários de bin/
```

## Documentação Doxygen

O GitLab gera a documentação apenas nos pipelines de merge requests com destino à branch `main`. Baixe o artefato do job `documentation`, extraia o arquivo e abra `doc/html/index.html`.

Para gerar o HTML localmente, rode `make docs` com o Doxygen 1.18 e o Graphviz no `PATH`.

## Histórico de lançamentos

- **0.6.0 — Sprint 9**

  - Aplicação dos patterns Parameter Object e Adapter, incluindo a adaptação do `BurgerStore`.
  - Refatoração do estoque para separar comandos e consultas, encapsular os lotes em `Inventory` e centralizar as regras de abertura de remessas no domínio.
  - Aprimoramento da interface gráfica com novas funcionalidades e testes de interação.
  - Adição de testes de contrato para os repositórios e documentação de testes, implementações e cabeçalhos.
  - Implementação do segundo corte de funcionalidades.

- **0.5.0 — Sprint 8**

  - Aplicação do padrão Handle/Body às classes concretas, separando a interface pública do estado interno.
  - Uso de cópia sob escrita para preservar o estado das outras instâncias quando um objeto é alterado.
  - Adição de testes unitários para o ciclo de vida e a cópia de objetos com Handle/Body.
  - Padronização de `build/` para a compilação local e os artefatos do CI.

- **0.4.0 — Sprint 7**

  - Implementação da interface gráfica em Qt.
  - Persistência de insumos, fornecedores, recebimentos e lotes em SQLite, incluindo o preço unitário dos itens.
  - Geração de bibliotecas dinâmicas para as camadas de apresentação (GUI), negócio (LN) e dados (DA).
  - Adoção da `BurgerFactory` para a criação de objetos do domínio.
  - Atualização do CI para compilar o aplicativo Qt, executar o teste de integração com SQLite e gerar a documentação Doxygen nos MRs para `main`.

- **0.3.0 — Sprint 6**

  - Separação das interfaces.
  - Criação dos testes unitários.

- **0.2.0 — Sprint 4**

  - Documentação do código no padrão Doxygen.
  - Adição de novo cenário de teste.
* **0.1.0 — Sprint 3**
  * Implementação da estrutura inicial do sistema.
  * Implementação das classes concretas.
  * Adição dos testes funcionais.
  * Configuração inicial de integração contínua (CI).

## Meta

---

Kaua Souza - [@KauaSouzzaa](https://gitlab.com/KauaSouzzaa) - [kauas.morais@gmail.com](mailto:kauas.morais@gmail.com)   

Miguel Andrade - [@migueandrade-ai](https://gitlab.com/migueandrade-ai) - [migueandrade@yahoo.com](mailto:migueandrade@yahoo.com)

Otávio Enrique Lopes de Lima - [@OtavioEnrique](https://gitlab.com/otavio.e.lopes.lima) - [otavio.e.lopes.lima@gmail.com](mailto:otavio.e.lopes.lima@gmail.com)   

Yuri Henrique Reis - [@yuri4417](https://gitlab.com/yuri4417) - [yuri.henrique@aluno.ufop.edu.br](mailto:yuri.henrique@aluno.ufop.edu.br) 

Projeto acadêmico, sem licença comercial. Veja `DER_menuOPS.pdf` para mais informações.

## Contributing

1. Faça o _fork_ do projeto (<https://github.com/yourname/yourproject/fork>)
2. Crie uma _branch_ para sua modificação (`git checkout -b feature/fooBar`)
3. Faça o _commit_ (`git commit -am 'Add some fooBar'`)
4. _Push_ (`git push origin feature/fooBar`)
5. Crie um novo _Pull Request_
