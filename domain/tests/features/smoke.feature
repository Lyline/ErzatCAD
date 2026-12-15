Feature: Domain smoke test
  Valide la chaine BDD complete contre la couche domain.

  Scenario: A new document is empty
    Given an empty document
    Then the document contains 0 objects
