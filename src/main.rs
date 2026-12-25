use std::fs;
use std::collections::HashMap;

fn main() {
    let mut input = fs::read_to_string("day_2.txt").unwrap();

    let mut current = 'r';
    // roygbv

    let mut dist_map = HashMap::new();
    dist_map.insert(('r', 'r'), 6);
    dist_map.insert(('r', 'o'), 1);
    dist_map.insert(('r', 'y'), 2);
    dist_map.insert(('r', 'g'), 3);
    dist_map.insert(('r', 'b'), 4);
    dist_map.insert(('r', 'v'), 5);

    dist_map.insert(('o', 'r'), 5);
    dist_map.insert(('o', 'o'), 6);
    dist_map.insert(('o', 'y'), 1);
    dist_map.insert(('o', 'g'), 2);
    dist_map.insert(('o', 'b'), 3);
    dist_map.insert(('o', 'v'), 4);

    dist_map.insert(('y', 'r'), 4);
    dist_map.insert(('y', 'o'), 5);
    dist_map.insert(('y', 'y'), 6);
    dist_map.insert(('y', 'g'), 1);
    dist_map.insert(('y', 'b'), 2);
    dist_map.insert(('y', 'v'), 3);

    dist_map.insert(('g', 'r'), 3);
    dist_map.insert(('g', 'o'), 4);
    dist_map.insert(('g', 'y'), 5);
    dist_map.insert(('g', 'g'), 6);
    dist_map.insert(('g', 'b'), 1);
    dist_map.insert(('g', 'v'), 2);

    dist_map.insert(('b', 'r'), 2);
    dist_map.insert(('b', 'o'), 3);
    dist_map.insert(('b', 'y'), 4);
    dist_map.insert(('b', 'g'), 5);
    dist_map.insert(('b', 'b'), 6);
    dist_map.insert(('b', 'v'), 1);

    dist_map.insert(('v', 'r'), 1);
    dist_map.insert(('v', 'o'), 2);
    dist_map.insert(('v', 'y'), 3);
    dist_map.insert(('v', 'g'), 4);
    dist_map.insert(('v', 'b'), 5);
    dist_map.insert(('v', 'v'), 6);

    let mut dist: u64 = 0;
    for op in input.chars() {
        dist += dist_map.get(&(current, op)).unwrap();
        current = op;
    }

    println!("{dist}");

    let mut chars: Vec<char> = input.chars().collect();
    chars.sort_by_key(|&c| dist_map.get(&('r', c)).unwrap());
    let result_2: String = chars.into_iter().rev().collect();

    dist = 0;
    for op in result_2.chars() {
        dist += dist_map.get(&(current, op)).unwrap();
        current = op;
    }
    println!("{dist}");
}

fn day_1() {
    let data = fs::read_to_string("input.txt").unwrap()
        .lines()
        .map(|l| l.parse::<u64>().unwrap())
        .collect::<Vec<_>>();

    let mut freq = HashMap::<u64, u64>::new();
    for id in data {
        *freq.entry(id).or_default() += 1;
    }

    let mut sorted_freqs = freq.iter().collect::<Vec<_>>();
    sorted_freqs.sort_by(|a, b| b.1.cmp(a.1));

    let a = sorted_freqs[0].0;
    let b = sorted_freqs[1].0;
    let c = sorted_freqs[2].0;

    let len = sorted_freqs.len();

    let d = sorted_freqs[len - 1].0;
    let e = sorted_freqs[len - 2].0;
    let f = sorted_freqs[len - 3].0;
    
    println!("{}", a * b * c);
    println!("{}", d * e * f);
}
