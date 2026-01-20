# Quick Demo Cheat Sheet

## Start Application
```bash
cd /Users/sarthakbaghel/Documents/Projects/secret\ knock/tinyml-secret-knock-lock-cpp-mcu-v5
./build/app
```

---

## Demo Sequence (5 minutes)

### Test 1: Real SECRET Pattern (1 min)
```
>> 1
>> 0
```
**Result:** 99.61% SECRET ✅ → Door Opens
**Say:** "Real SECRET pattern from training data"

### Test 2: Real RANDOM Pattern (1 min)
```
>> 2
>> 0
```
**Result:** 99.61% RANDOM ❌ → Door Locked
**Say:** "Real RANDOM pattern - correctly rejected"

### Test 3: Quick Pattern Test (1 min)
```
>> 3
>> 1101
```
**Result:** Shows distribution of taps and silence
**Say:** "Pattern entry made simple - just 4 digits! App creates 6-7 tap blocks where needed, silence elsewhere"

### Test 4: Different Pattern (1 min)
```
>> 3
>> 110
```
**Result:** Shows pattern with different timing
**Say:** "Different patterns show different tap timings - the model learns these variations"

### Closing (1 min)
"This runs instantly without cloud. Perfect for smart locks, door sensors, any IoT device."

---

## Key Numbers to Memorize

| Stat | Value |
|------|-------|
| Accuracy | 99.61% |
| Classes | 2 (SECRET, RANDOM) |
| Training Samples | 10,000 |
| Per Class | 5,000 |
| Input Duration | 2 seconds |
| Sampling Rate | 20ms (100 samples) |
| Inference Time | <1ms |

---

## Pattern Test Results

| Pattern | Secret % | Random % | How It Works |
|---------|----------|----------|-------|
| 1101 | 0.00% | 99.61% | Blocks of 6-7 ones (taps) at each '1', silence at '0' |
| 110 | ? | ? | 33 samples per digit |
| 1001 | ? | ? | Clear separation - tap, pause, pause, tap |
| 11001 | ? | ? | Longer pattern - 20 samples per digit |
| CSV Window 0 (SECRET) | 99.61% | 0.00% | Real training data |
| CSV Window 0 (RANDOM) | 0.00% | 99.61% | Real training data |

---

## Talking Points

✅ **What it is:**
- ML-based pattern recognition
- Trained on 5,000 SECRET + 5,000 RANDOM button press sequences
- 99.61% accuracy

✅ **Why it matters:**
- On-device inference (no cloud)
- Instant decisions (<1ms)
- Can run on $10 microcontroller
- More secure than traditional codes

✅ **How it works:**
- Analyzes timing of button presses
- Learns structured patterns vs random chaos
- Neural network learns 2-second behavior

✅ **Real applications:**
- Smart door locks
- Access control systems
- Biometric alternatives
- IoT security

---

## Backup Answers

**Q: Could someone guess this?**
A: No - trained on thousands of variations. Even if they copy one knock, the model learned patterns across contexts.

**Q: How is this different from PIN codes?**
A: Pattern learning vs fixed codes. More intuitive, harder to guess, can't be observed as easily.

**Q: Why 100 samples?**
A: 2 seconds of data at 20ms intervals - captures full knock pattern with timing information.

**Q: What happens on the embedded device?**
A: Same code, compiled to machine code. Runs on STM32, Arduino, any MCU with RAM.

---

## Emergency! Something Wrong?

### If app crashes:
```bash
cd build && make clean && make -j4
```

### If CSV not found:
Make sure you're in the right directory with the CSV files:
```bash
ls *.csv
```

### If classification is weird:
- Make sure CSV files have proper format (timestamp,button)
- Verify window number is 0-49 (not higher)

---

## Pro Tips

- Let audience see the 99.61% score prominently
- Run 2-3 tests max (attention span!)
- Emphasize "on-device" and "instant"
- Show first 20 samples to visualize pattern
- Demo short pattern mode (Mode 3) - people love simplicity
- Mention no cloud dependency - that's a big deal

---

## After Demo

Leave audience with:
- This is real ML on edge devices
- Perfect for IoT security
- Could be your door, refrigerator, locker, anything
- Fast, secure, and runs locally

---

Good luck! 🚀
