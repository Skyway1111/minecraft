# Three-gate lower bound at fixed chunks

**Computer-assisted proof, outside Lean.** The following argument and [panels.cpp](panels.cpp) rule out three gates and at most $2^{58}$ guesses at $(1,1),(1,3),(5,7),(1,0)$. Extending this to every in-border chunk with an odd coordinate remains open.

```sh
g++ -std=c++20 -O3 -march=native -fopenmp panels.cpp -o panels
./panels 1 1
./panels 1 3
./panels 5 7
./panels 1 0
```

Run these commands from this directory. The checker implements [the forward map](../../Minecraft/Reference.lean) in unsigned arithmetic. A nonzero exit means the check did not establish the lower bound. For example, `./panels 0 0` fails because every bit can be copied directly at the origin.

## Finite conditions

Call positions 5–63 high. For each set $T$ of at most three high positions, fix them to zero and set all other high bits to one except for a free block disjoint from $T$. Bits 0–4 are always free. The checker verifies two properties.

1. Take the 14 disjoint four-bit blocks starting at $5,9,\ldots,57$. In **each** block avoiding $T$, every triple of observation bits can simultaneously be zero for some world in this set.
2. For **at least** $4-|T|$ disjoint six-bit blocks avoiding $T$, every quadruple of observation bits can simultaneously be zero. The checker takes successive disjoint six-bit blocks starting at 5 until it has enough. The world may depend on the chosen block and observation positions.

A subset of a triple or quadruple inherits the property. Each listed chunk passed with 34,280 masks, 388,864 triple panels and 36,112 quadruple panels. The check enumerates every allowed world in each panel and intersects bit sets of rows where the specified observation bits vanish.

## Counting proof

Use [concreteUFast_gf2Fast](../../Minecraft/Computability/Unranker.lean#L769-L773) to obtain at most three gates of fan-in at most two. No high bit can be wired directly from an observation. Apply condition 1 with $T$ empty and a block avoiding that bit. No two distinct world positions can share an output wire, since all worlds must occur.

Let $P$ be the high positions wired directly from guess bits. The remaining high positions $H$ come from gates. Put $m=|H|$. Then $1\le m\le3$ since $|P|=59-m$ independent bits must fit in the guess budget. For the gates feeding $H$, count distinct input wires of three kinds. Let $q$ count observations, $d$ count guess wires already used in $P$, and $e$ count other guess wires. We have $q+d+e\le6$. Also $q\ge1$, since otherwise guesses alone would supply all 59 high bits.

**First, $e\ge m$.** With $g$ gates feeding $s$ selected outputs, at least $g-s$ of the $2g$ input slots are internal edges. This leaves at most $3+s$ distinct inputs. Suppose $e<m$. Choose an inclusion-minimal nonempty subset of $H$ whose size $s$ exceeds the number of other guess wires in its computation. Removing one output shows it uses exactly $s-1$ such wires. Thus at most four inputs are observations or direct $P$ wires. For each assignment to the selected positions, put its zeros in $T$. Make all observed inputs zero and the direct inputs one. If there are four observations there are no direct inputs, and condition 2 supplies a block avoiding the at most $s-|T|$ selected ones. Otherwise condition 1 supplies a block avoiding the selected positions and the direct inputs. The $s-1$ remaining input bits cannot produce all $2^s$ assignments. Consequently $e\ge m$, and the same internal-edge count gives $q+d\le3$.

**Second, most direct assignments preserve the needed extra inputs.** In each mixed-radix digit containing an extra input, rank its $P$ bits from most to least significant starting at 1. Give rank $j$ weight $2^{-j}$. The total weight over all digits is less than $e$. Exclude blocks touching $H$ or the $d$ direct inputs. At least $14-m-d$ blocks remain and $m+d+2e\le13$ since $q\ge1$. Choose a remaining block $G$ with weight below $1/2$.

For every assignment to $H$, condition 1 on this same $G$ yields a world with the $q$ observations zero, all $P$ bits outside $G$ one, and that assignment on $H$. Completeness gives a guess for each. Its $e$ extra input bits must distinguish the $2^m$ assignments because the other gate inputs are fixed.

Fix one such extra pattern. In each digit using it, keep all non-$P$ bits unchanged. Any assignment whose ordered $P$ bits in that digit are numerically no larger than before remains legal, since the encoded digit only decreases. Under a uniform assignment to $P$, the fraction exceeding the old value in that digit is at most the sum of weights of its $G$ bits. This follows by binary place value because all other $P$ bits were one. A union bound loses less than half the assignments. Digits without extra inputs allow every direct assignment by completeness and independence of mixed-radix digits.

Thus each of $2^m$ distinct extra patterns occurs with more than half the $2^{59-m}$ direct assignments. These are distinct guesses, exceeding $2^{58}$. This last count needs only that the patterns are legal guesses, even if they reconstruct a different world when other wires change.
