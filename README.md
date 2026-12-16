# Roteamento-de-Colaboracao-Multiagente
Este é um problema de otimização. Qualquer ordem de execução válida é aceita; soluções aproximadas são esperadas e nenhuma prova de otimalidade é necessária.

Plano de fundo

openJiuwen é uma plataforma de agentes de modelo de linguagem de grande escala (LLM) que pode combinar diversos agentes especializados, como planejadores, recuperadores, codificadores, raciocinadores, revisores e juízes. Para uma requisição do usuário, a plataforma deve executar cada agente disponível exatamente uma vez. Diferentes ordens de execução alteram o fluxo de informações, o custo em tokens, o ganho de colaboração e o risco. Sua tarefa é escolher uma ordem de execução que maximize a pontuação, respeitando todas as restrições.

Descrição do problema

ExistemN
agentes, indexados de1
paraN
Para cada agentei
, a entrada fornece sua pontuação de capacidadeQi
, comprimento de saídaOi
, preço do token de entradapemi
e preço do token de saídapfora​​i
.

Uma ordem de execução é uma permutação.π= (π1,π2, … ,πN)
, ondeπk
o agente foi executado na posiçãok
Deixepos (i)​​
denota a posição única do agentei
nesta permutação

Para cada par ordenado de agentes distintos( i , j )
,Seu , j
é o ganho da colaboração eReu , j
é o risco de propagação de erros quando o agentej
é executado imediatamente após o agentei
Apenas agentes consecutivos emπ
contribuem com esses valores

A ordem de execução é avaliada da seguinte forma.

Propagação de token. A solicitação original contémL0
fichas. O agente na posiçãok
recebe a solicitação original e as saídas de todos os agentes anteriores, então
Tk=L0+∑h = 1k − 1Oπh.
Custo do token. Agente executor .πk
custa
Custo​​​k=pemπkTk+pfora​​πkOπk.
O custo total do token éCusto =​​​∑Nk = 1Custo​​​k
.
Restrições de precedência. Cada restrição dadau → v
requerpos (u)< pos ( v )​​​​
.
Intervalos de posição. Cada agentei
tem um intervalo permitido[li,ri]
e deve satisfazerli≤ p o s ( i ) ≤ri
.
Orçamento de custo do token. Uma ordem de execução válida deve satisfazerCusto ≤B​​​
.
Cada agente deve aparecer exatamente uma vez. Uma saída que viole os requisitos de permutação, precedência, intervalo de posição ou orçamento é inválida.

Entrada
A entrada contém uma instância do problema.

A primeira linha contém três números inteiros.N
,L0
, eB
(1 ≤ N≤ 500
,1 ≤L0≤ 200000
,1 ≤ B ≤1015
): o número de agentes, o comprimento da solicitação original e o orçamento de custo do token.

O próximoN
linhas descrevem agentes1 , 2 , … , N
. Oi
A -ésima linha contémQi
,Oi
,pemi
, epfora​​i
:

Qi
é um número real (0 ≤Qi≤ 100
), a pontuação de capacidade;
Oi
é um número inteiro (0 ≤Oi≤ 50000
), o comprimento da saída;
pemi
é um número inteiro (1 ≤pemi≤ 10000
), o custo por token de entrada;
pfora​​i
é um número inteiro (1 ≤pfora​​i≤ 10000
), o custo por token de saída.
O próximoN
As linhas contêm a matriz de colaboração.S
. Oi
A -ésima linha contémSeu , 1,Seu , 2, … ,Sem​​
(0 ≤Seu , j≤ 100
É garantido queSeu , eu= 0
.

O próximoN
As linhas contêm a matriz de risco.R
. Oi
A -ésima linha contémReu , 1,Reu , 2, … ,Rem​​
(0 ≤Reu , j≤ 1
É garantido queReu , eu= 0
Ambas as matrizes são orientadas e não precisam ser simétricas.

Todos os números reais na entrada, incluindo todosQi
,Seu , j
, eReu , j
, segue exatamente este formato:

de um a três dígitos antes de um ponto decimal opcional;
Se houver um ponto decimal, serão indicados de um a três dígitos após ele.
Não há sinal inicial nem expoente. Portanto , 0 , 12,5 e 100.000 são valores válidos, enquanto 0,5 , 5 , +5 , 1e-3 , NaN e inf não são. O valor numérico também deve estar dentro do intervalo especificado.
A próxima linha contém um número inteiro.M
(0 ≤ M≤ 5000
), o número de restrições de precedência. Cada um dos próximosM
linhas contêm dois números inteirosu
ev
(1 ≤ u , v ≤ N
,u ≠ v
), representando a restriçãou → v
: agenteu
deve executar antes do agentev
O grafo de precedência é acíclico e todas as arestas direcionadas são distintas.

O finalN
As linhas contêm os intervalos de posição.i
A -ésima linha contém dois números inteiros.li
eri
(1 ≤li≤ri≤ N
), o que significa que o agentei
deve executar em uma posição em[li,ri]
.

Os tokens de entrada são separados por espaços em branco ASCII (espaços, tabulações ou quebras de linha); os analisadores não devem depender das quebras de linha exibidas. No tamanho máximo, as duas matrizes contêm500000
As entradas são de valor real, portanto, recomenda-se o uso de buffers de entrada. É garantido que pelo menos uma ordem de execução satisfaça todas as restrições de precedência, todos os intervalos de posição e o orçamento de custo de tokens.

Saída
Imprimir exatamenteN
números inteiros decimais convencionaisπ1,π2, … ,πN
, separados por espaços ou quebras de linha, ondeπk
o agente foi executado na posiçãok
Cada número inteiro de1
paraN
deve aparecer exatamente uma vez, e a ordem de execução resultante deve satisfazer todas as restrições da declaração.

Zeros à esquerda são permitidos, mas cada identificador deve conter no máximo 10 dígitos e nenhum sinal. Os identificadores podem ser separados por espaços em branco ASCII (espaços, tabulações ou quebras de linha). Não imprima a pontuação nem qualquer outra informação.

Seu objetivo é gerar uma ordem de execução válida com a maior pontuação possível. O material do problema inclui o arquivo fonte files/local_scorer.cpp . Por exemplo, em um sistema Unix, compile-o com g++ -O2 -std=c++17 files/local_scorer.cpp -o local_scorer e execute-o como ./local_scorer INSTANCE OUTPUT . Sua saída não precisa ser igual à saída de exemplo ou a uma solução da banca examinadora.

Pontuação
Para uma ordem de execução válidaπ
, definir

Q =∑Ni = 1Qi
;
G =∑N− 1k = 1Sπk,πk + 1
;
E=∑N− 1k = 1Rπk,πk + 1
;
Custo =​​​∑Nk = 1(pemπkTk+pfora​​πkOπk)
.
Apenas pares consecutivos contribuem paraG
eE
Porque cada agente aparece exatamente uma vez,Q
é constante; a ordem afetaG
,E
, eCusto​​​
.
Vamos
U= Q + 100 ( N− 1 ) .
Como toda colaboração gera, no máximo, ganho.100
,U
é um limite superior paraQ + G
SeU> 0
, o teste contribui
Pontos =100⋅​​​​​Q + GUe− Custo / B​​​e− 0,002 E.
Assim, cada saída válida recebe uma pontuação em[ 0 , 100 ]
, calculado diretamente a partir da instância e do pedido submetido, não normalizado em relação a uma solução do júri. SeU= 0
(equivalentemente,N= 1
eQ1= 0
), o fator de qualidade é definido como sendo1
Um pedido comCusto =B​​​
recebe um fator de custo dee− 1
em vez de zero

O risco cumulativoE
cresce com o comprimento do percurso; nos testes mais longos, o fator de risco pode ser tão pequeno quantoe− 0,002 ⋅ 499≈e− 1
Assim, o risco pode ser comparável ao ganho de colaboração e ao custo do token. Os testes finais incluem famílias controladas nas quais cada um desses três termos dependentes da ordem é relevante. Uma saída inválida, incluindo uma ordem comCusto >B​​​
, recebe0
pontos para esse teste. Os pontos por teste são registrados com dez casas decimais.

Cada teste é avaliado independentemente. Uma saída inválida, um limite de tempo excedido, um erro de tempo de execução ou um limite de memória excedido em um teste contribuem para a pontuação final.0
para esse teste; a avaliação continua nos testes restantes. A pontuação total do participante é a soma dos pontos por teste ao longo dos testes utilizados na fase de competição. O conjunto de testes preliminares contém25
testes e o conjunto de testes final contém100
testes. Cada teste preliminar tem exatamente quatro versões finais com a mesma quantidade de agentes e família de geradores, mas com sementes novas e distintas. O conjunto de testes final, portanto, preserva os pesos e a distribuição de tamanho dos cenários preliminares. Apenas a última submissão com pontuação positiva (> 0 pontos) é usada para teste do sistema; todas as outras submissões são ignoradas. A seleção de submissões, desempate e reavaliação seguem o anúncio do concurso e a configuração do organizador.

Exemplos
Entrada:
4 10 150
20.0 4 1 2
18.0 2 3 1
25.0 6 2 1
15.0 1 1 1
0 3 15 2
8 0 7 1
4 5 0 12
1 1 1 0
0 0,08 0,04 0,10
0,03 0 0,06 0,09
0,07 0,05 0 0,02
0,10 0,10 0,10 0
2
1 3
3 4
1 3
1 2
2 3
4 4
Saída:
2 1 3 4
Entrada:
3 1 302
1 100 1 1
0 0 100 1
0 0 100 1
0 0 0
0 0 0
0 0 0
0 0 0
0 0 0
0 0 0
0
1 3
1 3
1 3
Saída:
2 3 1
Observação
No primeiro exemplo, os agentes executam na seguinte ordem:2 , 1 , 3 , 4
Suas posições satisfazem todos os intervalos e as restrições de precedência.1 → 3
e3 → 4
ambos contêm

As contagens de tokens de entrada são10
,12
,16
, e22
Os custos individuais são

agente2
:3 ⋅ 10 + 1 ⋅ 2 = 32
;
agente1
:1 ⋅ 12 + 2 ⋅ 4 = 20
;
agente3
:2 ⋅ 16 + 1 ⋅ 6 = 38
;
agente4
:1 ⋅ 22 + 1 ⋅ 1 = 23
.
AssimCusto =113≤150​​​
.
Além disso,Q = 78
e somente pares consecutivos contribuem:
G =S2 , 1+S1 , 3+S3 , 4= 35 ,E=R2 , 1+R1 , 3+R3 , 4= 0,09
AquiU= Q + 100 ( N− 1 ) = 378
, portanto, os pontos para este pedido são
100 ⋅78 + 35378e− 113 / 150e− 0,002 ⋅ 0,09≈ 14,07149

No segundo exemplo, os agentes2
e3
deve ser executado antes do agente1
para atender ao orçamento. Para o pedido mostrado2 , 3 , 1
, os três custos de invocação são100
,100
, e101
, totalizando301 ≤ B = 302
. A menos que seja um agente1
é o último, seu100
Os tokens de saída fazem com que o custo total exceda o orçamento: colocá-los no meio custa menos.100 + 101 + 10100 = 10301 > 302
E colocá-lo em primeiro lugar também está acima do orçamento. A pontuação resultante é aproximadamente0,18363
pontos
