# Benchmark Genumi v0.2.0 (host)

Genumi est exécuté réellement en host via answer_for.

| catégorie | prompt | needle | Genumi |  |
|---|---|---|---|
| cours | cours de mathematiques | calcul litteral | OK |  |
| cours | cours | sti2d | OK |  |
| calcul | 123456789012345678901234567890+1 | 123456789012345678901234567891 | OK |  |
| calcul | 99999999999999999999*99999999999999999999 | 9999999999999999999800000000000000000001 | OK |  |
| proba | P(A)=0.4, P(B)=0.5, P(A et B)=0.2, probabilité de A sachant B ? | 0,4 | OK |  |
| calcul | Un article coûte 80 € et est soldé à 25 %. Nouveau prix ? | 60 | OK |  |
| calcul | intégrale de x^2 de 0 à 3 | 9 | OK |  |
| calcul | f(x)=2x+1 calculer f(3) | f(3)=7 | OK |  |
| maths | triangle rectangle cotes 3 et 4 hypotenuse ? | 5 | OK |  |
| elec | U=12 V, I=0.5 A, resistance ? | 24 | OK |  |
| chimie | combien de moles dans 36 g d'eau, M=18 ? | 2 | OK |  |
| traduction | traduis l'ordinateur et la souris en anglais | computer | OK |  |
| proba | loi binomiale schéma de Bernoulli | B(n,p) | OK |  |
| svt | qu'est-ce qu'une mutation ? | mutation | OK |  |
| francais | COD et COI en français ? | COI | OK |  |
| EE | impédance Z=R+jX module ? | Xc=1/(C w) | X |  |
| maths | module nombre complexe z=a+ib | racine | X |  |
| matrices | résoudre un système avec matrices pivot de Gauss | gauss | OK |  |
| matrices | déterminant matrice inversible ? | inversible | OK |  |
| jeu | 8ball est-ce que je vais réussir ? | 8ball | OK |  |
| blague | pourquoi les physiciens aiment les piles ? | potentiel | OK |  |
| langue | salutations en italien | ciao | OK |  |
| philo | y a-t-il une nature humaine ? | essentialisme | OK |  |
| philo | les classes sociales existent-elles encore ? | bourdieu | OK |  |
| philo | Augustin qu'est-ce que le temps ? | distension | X |  |
| philo | Kant et les Lumières ? | categorique | OK |  |
| philo | pourquoi obéit-on ? La Boétie | servitude | OK |  |
| francais | germinal problématique travail détruit homme fonder | germinal | OK |  |
| francais | Le Cid faut-il punir le père de Chimène ? | chimene | OK |  |
| francais | Le Menteur Dorante mensonge | dorante | OK |  |
| francais | On ne badine pas avec l'amour Rosette | rosette | OK |  |
| francais | Pour un oui ou pour un non Sarraute dispute | dispute | OK |  |
| francais | Pot-Bouille Zola morale bourgeoise | morale | OK |  |
| francais | Pluie et vent sur Télumée Miracle mémoire | mémoire | OK |  |
| sti2d | quelles sont les spécialités STI2D ? | i2d | OK |  |
| sin | chaîne d'acquisition SIN capteur CAN | CAN | OK |  |
| exercice | exercices de maths nouveaux à chaque demande | Exercice 1 | OK |  |

## Scores

- Genumi : 34/37

## Gaps Genumi (présents ailleurs, absents de Genumi)

