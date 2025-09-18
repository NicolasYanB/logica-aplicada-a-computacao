# Lista de lógica aplicada a computação

Dado a limitações da linguagem C usaremos as seguintes convenções para a linguagem
- Poderão ser usados qualquer caractere do alfabeto para as variáveis (maiusculas ou minusculas)
- A negação é representada como o caractere '~'
- disjunção: '|'
- conjunção: '&'
- condicional (se então): '>'
- equivalência (se e somente se): '='

## Questão 3:
***Faça um programa em C ou em Python que recebe uma sentença da lógica proposicional e
verifique se ela é satisfatível.***

ao rodar o programa escreva uma sentença proposicional, exemplo: ```(p > q) | (r = q)``` e a saída será uma string que dirá se o programa é ou não satisfatível.

Para resolver esse problema foi usado uma tecnica de parsing, transformando a sentença em uma árvore, em seguida foi feito um algorítmo de brute force que testa todas as possibilidades de entrada e se alguma retornar verdadeira o programa exibe a saída indicando que é satisfatível, caso contrário a saída indicara que não é satisfatível.

## Questão 4:
***Escreva um programa em C que receba como entrada duas sentenças quaisquer na linguagem da lógica proposicional, verificando e informando se elas duas são logicamente equivalentes. A verificação deverá ser feita analiticamente com o suporte da tabela de equivalências vista em aula.***

O programa recebe duas sentenças no mesmo padrão de entrada da questão anterior e retorna se são equivalentes ou não

Foi usado o mesmo algorítmo de parsing da questão anterior e uma ideia de brute force semelhante, que retorna assim que houver alguma discrepância.

## Questão 5
***Desenvolva um programa que traduza um argumento com sentenças expressas em linguagem natural (português) para suas correspondents na linguagem da lógica proposicional. Isto é, faça um programa tradutor que receba como entrada um argumento com sentenças em linguagem natural e realize sua conversão para uma correspondente na linguagem da lógica proposicional. Caso queira simplificar um pouco, utilize o repertório com os 12 símbolos proposicionais seguintes: M, N, O, P, Q, R, S, U, V, X, Y, Z.***

Recebe como entrada uma sentença em linguagem natural e retorna seu equivalente em lógica com os simbolos apresentados e no mesmo formato das demais questões.

Nesse caso foi usado um algoritmo iterativo mais simples, que apenas substitui as sentenças por letras e os conectivos encontrados pelos caracteres respectivos, além disso o caso específico quando a negação se encontra no meio da sentença também foi tratado.



