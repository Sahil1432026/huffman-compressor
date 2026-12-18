# Huffman Compressor

A minimal C++ command-line tool for lossless file compression and decompression using Huffman coding.

## Build

```bash
make
```

## Usage

**Compress:**
```bash
./huffman -c <input_file> <output_file.huf>
```

**Decompress:**
```bash
./huffman -d <input_file.huf> <output_file>
```

**Example:**
```bash
./huffman -c samples/sample.txt sample.huf
./huffman -d sample.huf restored.txt
diff samples/sample.txt restored.txt
```

**Benchmark with a 10 MB file:**
```bash
yes "hello world! huffman compression sample text aaaabbbbcccc." | head -c 10485760 > test10mb.txt
./huffman -c test10mb.txt test10mb.huf
./huffman -d test10mb.huf restored10mb.txt
diff test10mb.txt restored10mb.txt
```

## `.huf` File Format

| Section | Size | Description |
| :--- | :--- | :--- |
| Original size | 8 bytes (`uint64_t`) | Total byte count of the uncompressed file |
| Unique count | 4 bytes (`uint32_t`) | Number of distinct byte values |
| Frequency table | `uniqueCount × 9` bytes | Sorted `(uint8_t byte, uint64_t freq)` entries |
| Payload | Variable | Bit-packed Huffman-encoded data |

Using `std::map<uint8_t, uint64_t>` keeps the frequency table sorted so both compression and decompression rebuild the exact same Huffman tree.

## Notes

- Works on any file type using binary I/O (`"rb"` / `"wb"`).
- Best compression ratios are on data with statistical redundancy (plain text, logs, CSV, JSON, uncompressed media). Already-compressed formats (`.jpg`, `.png`, `.pdf`) will stay around ~100%.
- Tiny files may expand because the frequency table header can be up to ~2.3 KB.
