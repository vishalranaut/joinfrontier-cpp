# Databases

## Goal

Choose plans under uncertain cardinality.

## Decision

Index plans by relation subset. Enumerate binary partitions once, reject cross joins and propagate lower and upper cardinality estimates using edge selectivity intervals. Minimize worst-case cumulative rows, breaking ties by the lower estimate. Return a fully parenthesized join order.

## Constraints

Exhaustive bushy enumeration is capped at 12 input relations. Statistics assume independent predicates. Long double arithmetic models fractional expected rows. A disconnected graph has no legal result.

## Verification

Compare alternative join shapes over changing relation sizes. Ensure disconnected inputs have no valid plan. Run [the checks](../checks.cpp) with `bash verify.sh`. The optional `bash benchmark.sh` measures the full verification cycle, including tool startup and compilation where applicable.
