# Mode 3: Pattern Distribution Explanation

## How Pattern "1101" Gets Distributed

### Input Pattern: `1101`
- 4 digits
- Will be spread across 100 samples
- **Each digit gets:** 100 ÷ 4 = **25 samples**

### Distribution Algorithm:

**Digit 0: '1' (Tap)**
```
Samples 0-24:   [····11111········]  ← Block of 6-7 ones centered
                 9 zeros + 7 ones + 9 zeros = 25 samples total
```

**Digit 1: '1' (Tap)**
```
Samples 25-49:  [····11111········]  ← Block of 6-7 ones centered
                 9 zeros + 7 ones + 9 zeros = 25 samples total
```

**Digit 2: '0' (Silence)**
```
Samples 50-74:  [·················]  ← All zeros (silence)
                 0 ones + 25 zeros = 25 samples total
```

**Digit 3: '1' (Tap)**
```
Samples 75-99:  [····11111········]  ← Block of 6-7 ones centered
                 9 zeros + 7 ones + 9 zeros = 25 samples total
```

### Final 100-Sample Array:
```
[00000000011111110000][00000000011111110000][0000000000000000000000000][00000000011111110000]
    Tap (25)              Tap (25)              Silence (25)               Tap (25)
```

Or visually:
```
0000000001111111000000000000000011111110000000000000000000000000000000000000000011111110000
····························▓▓▓▓▓▓▓····························▓▓▓▓▓▓▓············································▓▓▓▓▓▓▓····
```

## Why This Design?

1. **Real-world accuracy:** Each '1' becomes a realistic tap (6-7ms of continuous press)
2. **Realistic spacing:** The timing between taps is realistic
3. **Model compatibility:** Matches the structure the model was trained on
4. **Simplicity:** Just type 4-5 digits instead of 100 values
5. **Visualization:** Easy to see tap vs silence patterns

## Examples

### Pattern: `110`
- 3 digits
- Each gets 33 samples (with 1 extra distributed to first digit)
- Result: Tap (34) + Tap (33) + Silence (33)

### Pattern: `1001`
- 4 digits
- Each gets 25 samples
- Result: Tap (25) + Silence (25) + Silence (25) + Tap (25)
- Clear separation between initial and final tap

### Pattern: `11001`
- 5 digits
- Each gets 20 samples
- Result: Tap (20) + Tap (20) + Silence (20) + Silence (20) + Tap (20)

## Implementation Details

The algorithm:
1. Calculate `samples_per_digit = 100 / pattern_length`
2. Calculate `remainder = 100 % pattern_length`
3. For each digit in pattern:
   - If `'1'`: Create centered block of 6-7 ones, padding with zeros
   - If `'0'`: Fill entire position with zeros
4. Distribute remainder among first digits if needed

This ensures:
- ✅ Uniform distribution across 100 samples
- ✅ Realistic tap blocks (not just single values)
- ✅ Proper temporal structure
- ✅ Simple user input (4-5 digits)
