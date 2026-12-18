Feature: Test de fumée du Domaine
  Valide la chaine BDD complète contre la couche domain

  Scenario: Un nouveau document vide
    Given un document vide
    Then le document contient 0 objet