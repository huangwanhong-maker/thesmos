# formation: The Formation Of Groups Within Groups

Status: `draft` (decision 0017).

## 1. Concept

Persons and operatives group under norms and form an entity; such entities group in turn, to any depth. A group is formed within one upstream group, under that group's formation rules. This module holds what is data: the part `formation` of a charter, with one rule for each kind of group formed within (who may found, the kinds of party among the first holders with their bounds, how a petition is decided, what the draft charter must satisfy, a limit, a term, how far the requirements bind), and the language of requirements.

A requirement is a statement about a written charter, read by a grammar in BNF on morphe and evaluated on the charter's document: a path of member names with `*` for every member, a test (`is present`, `is`, `is one of`, `contains`, a comparison with a number), the quantifiers `every`, `some` and `no`, negation and conjunction. It is decidable on every document and says where it fails. Examples: `claims.outsiders is 'true'`; `every aggregation.*.count-by is one of 'provider', 'origin', 'person'`; `positions at most 12`; `not formation is present`.

Read as productions, the formation rules of every charter are a grammar of formation: a kind, and each kind of party among its members with its bounds. What reads a state (the petition, the examination, the register, the certificate, the birth and the end of a group) is the chronicle's.

## 2. Content

`Clause`, `Requirement`, `read_requirement`, `Failure`, `failure`, `holds`, `why`; `Bound`, `Rule`, `Rules`, `read_rule`, `read`, `bindings`, `silences`, `production`.

## 3. Checks

`tests/check_requirements.cpp`, 8: every form of clause read and what is none refused with a diagnosis; 31 requirements true or false of the example charter, with the place of a failure; Proposition 48 on 300 random documents and 3,600 clauses; the part formation read with every clause, its faults named, its productions. The formation of groups in the fold is checked in `chronicle/tests/check_formation.cpp`, their birth across records in `crossings/tests/check_births.cpp`.
