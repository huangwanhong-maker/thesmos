# 0015. A Notary's Own Record Of A Witness

**Date** 2026-11-29

## Context

A community that serves as a notary can itself receive a passport under a constitution accepting witnessed heads. Its admitted chronicle contains the original attestation. The verifier previously consulted reported foreign heads alone. Recognition of oneself is constitutionally refused.

## Decision

When the witness names the receiving community as notary, the fold recomputes the Merkle root of the witness's stated prefix of the receiving community's own journal. A matching head enters the passport verifier's trust set. The verifier checks the original attestation and inclusion proof, the mandate chain and the receiving community's policy. Prefixes are computed with the same journal leaf used to issue crossing proofs. Presentations at other communities retain the recognition and reporting rules.

## Verification

The native presentation suite exercises an attestation made before the receiving community advanced its own chronicle, a different root and a prefix extending past the host's admitted entries. The change supplies an evidentiary basis for registry filing. It grants no office or right to vote.
