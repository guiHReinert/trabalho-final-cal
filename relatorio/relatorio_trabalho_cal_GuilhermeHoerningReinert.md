```{=latex}
\begin{titlepage}
\center
	{\textbf{UNIVERSIDADE DO ESTADO DE SANTA CATARINA -- UDESC}}
		
	{\textbf{CENTRO DE CIÊNCIAS TECNOLÓGICAS -- CCT}}
		
	{\textbf{PROGRAMA DE GRADUAÇÃO -- BACHARELADO EM CIÊNCIA DA}}
    		
	{\textbf{COMPUTAÇÃO}}
		
	\vfill
    
	{\textbf{GUILHERME HOERNING REINERT}}

	\vfill

	{\textbf{\large RELATÓRIO DO TRABALHO FINAL DE COMPLEXIDADE DE ALGORITMOS: ANÁLISE DE SOLUÇÃO DO PROBLEMA DO CAIXEIRO VIAJANTE POR COLõNIA DE FORMIGAS}} \\[0.2cm]
	%{\large }

	\vfill
	\vfill

	{\textbf{JOINVILLE}}
	\par
	{\textbf{2026}}
	\vspace{1cm}
\end{titlepage}
\tableofcontents
\newpage
```
## Introdução

O problema do caixeiro viajante atualmente é de categoria $NP\text{-}Difícil$, portanto não se encontrou solução polinomial para ele. Busca-se para esta classe de problemas soluções heurísticas que, apesar de poderem ser demoradas ou custosas, são práticas ou pelo menos utilizáveis na maioria dos contextos. A colônia de formigas surge como uma abordagem neste estilo e de inspiração biológica, dada a organização das colônias na estratégia de formar caminhos e obter recursos. Se localiza entre um dos algoritmos mais eficientes para o problema, principalmente quando comparado a práticas mais simples como *brute force*.

## Definição do Problema

Dado um grafo, deve-se encontrar um caminho qualquer que passe por todos os nós deste grafo, sem repetir nenhum nó, e até retornar ao nó inicial. Podem haver variações do problema como grafos direcionados assimétricos (uma aresta de $A$ para $B$ pode não ter a recíproca de $B$ para $A$), algumas "cidades" ou nós podem estar bloqueados, logo nós desconexos ao grafo, e as arestas podem ter custos diferentes entre si ou entre os caminhos de ida e volta.

Utilizou-se a variação do problema onde o grafo é direcionado assimétrico e, por integração ao algoritmo de colônia de formigas, também possui custos associados às arestas.

## Solução Proposta

No trabalho proposto foi decidido aplicar o algoritmo construtivo de colônia de formigas. O arquivo base do algortimo foi disponnibilizado pelo professor no Moodle pelo nome "Caixeiro - Backtracking - AntColony", ou nome de arquico `caixeiro.c`. O arquivo é composto por uma série de funções comunicadas entre si por variáveis globais de quandidade de nodos `N`, grafo `GRAPH`, lista de nós `NODES`, matrizes de feromônios `AntPhero` e `AntPhero2`, lista de solução `solucao` e de melhores soluções para a colônia de formigas `best`.

### Adaptação do Algoritmo Original

Originalmente `caixeiro.c` implementava a colônia de formigas especificamente para o caso de uma TSP (*Traveling Salesman Problem*) simétrica, com matrizes triangulares espelhadas entre si e diagonal arbitrária. A matriz `GRAPH` era carregada internamente por valores inteiros aleatórios e as demais variáveis globais dependiam do tamanho expresso por `N`, mas no algoritmo desenvolvido foi implementado no módulo `parser` a extração dos dados dos problemas coletados pelo módulo `database`. As demais variáveis foram disperçadas para as funções que dependiam delas por chamadas entre estas funções.

Também foi corrigida toda a implementação da colônia de formigas para suportar grafos ATSP. Como em funções que, ao criar `AntPhero2` espelhava `AntPhero`, ou arestas de uma matriz triangular que ao mesmo tempo eram consideradas semelhantes as da outra matriz, por exemplo.

### Estrutura e Execução

O algoritmo foi adaptado para encaixar numa estrutura de projeto modularizada: uma série de *headers*, arquivos fonte em C  (ambos constituindo um par de um módulo) e um agregador de comandos *Makefile* para unificar a compilação e execução do código. O fluxo de execução do projeto é centrado em `main.c`, composto por

1. Selecionar no terminal um problema presente no banco ou pelo menu;
2. Será criado um objeto `struct Problema` com as principais informações do arquivo e outro objeto `struct Grafo` associado;
3. O grafo armazenará a matriz do problema ATSP por meio de uma matriz de custos com a diagonal desconsiderada para os cálculos;
4. O algoritmo heurístico será aplicado por `void ant_colony(Grafo* grafo)`, com *output* próprio e tempo decorrido de implementação.

### Compilação

Baseada no Makefile do projeto. Há duas principais abordagens de compilação:

1. Pode-se especificar o nome de um arquivo exclusivamente ATSP presente no banco de problemas, ou diretório "problemas".

```bash
make
make run FILE=\<nome_do_arquivo>
```

2. Caso o nome de nenhum arquivo seja escrito, na execução do programa aparecerá um menu listando os arquivos do banco de problemas e basta selecionar o arquivo pelo seu índice.

```bash
make
make run
```

### Dependências

O projeto foi compilado e testado integralmente no sistema operacional Linux e na linguagem C. São elas

1. GCC;
2. GNU *Make*;
3. *dirent.h* e bibliotecas padrão para C.

## Testes Realizados e Resultados

Foi utilizado o banco de problemas disponibilizado pela TSPLIB, com matrizes de custos assimétricas completas para testes de soluções do caixeiro viajante. Cada problema possui uma dimensão específica, ou uma quantidade de nós do grafo próprias, mas todos seguem o padrão de atribuir custos diferentes para cada aresta direcionada. Uma vez que o *parser* foi construído tendo como base a formatação expecífica deste banco, o texto de problemas de outras fontes ou o código precisariam ser adaptados para poder se comunicar.

Os arquivos presentes no banco variam de dimensão entre 17 e 443 nós, emtre `br17.atsp` e `rbg443.atsp` respectivamente. `br17.atsp` é o único arquivo com tempo de execução inferior a 1 segundo, enquanto o arquivo imediatamente superior em dimensão `ft53.atsp` se limitou entre 4 s e 5 s. Estima-se que, considerada um conjunto semelhante de regras de formação das matrizes de cada arquivo, a sua dimensão seja um fator mais determinante para a complexidade de tempo e de espaço do que os custos das arestas.

## Conclusão

O algoritmo de colônia de formigas é uma abordagem relativamente simples e eficiente de implementar para instâncias do caixeiro viajante. Uma vez que os problemas do banco utilizado pelo projeto possuem todos matrizes completas e geração de dados aparentemente aleatória mas não descontextualizada, estes representam também possibilidades pessimistas de problemas e representam uma minoria dos casos que seguirá esta tendência.

## Referências

1. REINELT, Gerhard. TSPLIB—A Traveling Salesman Problem Library. *ORSA Journal on Computing*, v. 3, n. 4, p. 376–384, 1991. Disponível em: [https://comopt.ifi.uni-heidelberg.de/software/TSPLIB95/](https://comopt.ifi.uni-heidelberg.de/software/TSPLIB95/?utm_source=chatgpt.com). Acesso em: 2 dez. 2026.
2. Dorigo, Marco & Birattari, Mauro & Stützle, Thomas. (2006). Ant colony optimization. IEEE Computational Intelligence Magazine. 1. 28-39. 10.1109/MCI.2006.329691. 
