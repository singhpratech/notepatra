// SPDX-License-Identifier: GPL-3.0-or-later

//! Cheapest-first enumeration over a sequence of choice points.

use std::cmp::Reverse;
use std::collections::BinaryHeap;

/// Calls `visit` with one choice index per unit, cheapest total cost first,
/// each combination exactly once, until `visit` returns true or `max_visits`
/// combinations were seen. Each unit's costs must be sorted ascending.
pub fn enumerate(costs: &[Vec<u16>], max_visits: usize, mut visit: impl FnMut(&[usize]) -> bool) {
    // Only units with a real choice take part in the search.
    let amb: Vec<usize> = (0..costs.len()).filter(|&i| costs[i].len() > 1).collect();
    let mut choice = vec![0usize; costs.len()];
    if amb.is_empty() {
        visit(&choice);
        return;
    }
    let mut heap: BinaryHeap<Reverse<(u32, Vec<u16>)>> = BinaryHeap::new();
    heap.push(Reverse((0, vec![0u16; amb.len()])));
    let mut visits = 0;
    while let Some(Reverse((cost, v))) = heap.pop() {
        for (k, &u) in amb.iter().enumerate() {
            choice[u] = v[k] as usize;
        }
        visits += 1;
        if visit(&choice) || visits >= max_visits {
            return;
        }
        // Successors bump positions at or after the last non-zero one, so every
        // vector has exactly one parent and is generated once.
        let last = v.iter().rposition(|&x| x != 0).unwrap_or(0);
        for k in last..amb.len() {
            let alts = &costs[amb[k]];
            let next = v[k] as usize + 1;
            if next < alts.len() {
                let mut w = v.clone();
                w[k] = next as u16;
                // Ascending costs: the step is never negative. (The first
                // alternative may cost more than 0, so `cost - alts[..]`
                // would underflow.)
                let c = cost + (alts[next] - alts[v[k] as usize]) as u32;
                heap.push(Reverse((c, w)));
            }
        }
    }
}

#[cfg(test)]
mod t {
    use super::*;

    #[test]
    fn cheapest_first_and_unique() {
        let costs = vec![vec![0, 2], vec![0], vec![0, 1, 5]];
        let mut seen = Vec::new();
        enumerate(&costs, 100, |c| {
            seen.push(c.to_vec());
            false
        });
        assert_eq!(seen.len(), 6);
        let total =
            |c: &Vec<usize>| -> u16 { c.iter().enumerate().map(|(i, &j)| costs[i][j]).sum() };
        for w in seen.windows(2) {
            assert!(total(&w[0]) <= total(&w[1]));
        }
        let mut uniq = seen.clone();
        uniq.sort();
        uniq.dedup();
        assert_eq!(uniq.len(), 6);
    }

    /// The first alternative of a unit may cost more than 0 (Korean gaps).
    #[test]
    fn nonzero_first_cost() {
        let costs = vec![vec![1, 2], vec![3, 3, 7]];
        let mut seen = Vec::new();
        enumerate(&costs, 100, |c| {
            seen.push(c.to_vec());
            false
        });
        assert_eq!(seen.len(), 6);
        assert_eq!(seen[0], vec![0, 0]);
    }
}
