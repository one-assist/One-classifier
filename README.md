# One Classifier

A C++ text-processing and intent-classification project developed as part of [One](https://github.com/one-assist/One). It explores the foundations of a custom classification pipeline, from tokenization and vocabulary construction to TF-IDF features.

> **Status:** Early development. The current executable reads a sentence and prints the frequencies of recognized words. Intent prediction and a complete TF-IDF pipeline are still under development.

## Current implementation

- Loads command examples from a JSON dataset organized by intent.
- Builds a vocabulary with an integer ID for each unique word.
- Converts input text to lowercase and splits it on whitespace.
- Counts recognized words, ignoring tokens outside the vocabulary.
- Calculates term frequency internally, although the executable currently prints only raw counts.
- Includes preliminary IDF calculation and binary serialization code, neither of which is called by the current executable.

The dataset covers application control, search, tasks, command history, music playback, volume control, updates, and assistant requests. These labels describe the intended classification targets; the executable does not execute commands or return intent labels yet.

## Build and run

### Requirements

- A C++ compiler with C++17 support or later.
- CMake 3.16 or later.
- A build tool supported by your CMake generator.

The repository includes the `nlohmann/json` header under `include/nlohmann/`.

```bash
git clone https://github.com/one-assist/One-classifier.git
cd One-classifier
cmake -S . -B build -DCMAKE_CXX_STANDARD=17
cmake --build build --config Release
```

Run from the repository root so the relative dataset path resolves correctly.

**Linux / macOS:**

```bash
./build/program
```

**Windows PowerShell, with a Visual Studio generator:**

```powershell
.\build\Release\program.exe
```

With a single-configuration Windows generator, the executable is typically located at `.\build\program.exe`.

### Example

```text
Insert something:
open open firefox
open:2
```

`open` exists in the current vocabulary, while `firefox` does not and is ignored. When multiple recognized words are printed, their order is unspecified.

## Dataset

Command examples are stored in `src/dataset/dataset.json`. Each key is an intent label, and its value is an array of example phrases:

```json
{
  "OPEN_APP": ["open the", "launch the", "launch", "start"],
  "CLOSE_APP": ["close the", "close", "quit", "exit"]
}
```

The vocabulary is rebuilt from this file when the executable runs. Input normalization currently differs from dataset processing: input is lowercased, while vocabulary construction preserves the dataset's original casing and punctuation.

## Source layout

| Path | Purpose |
| --- | --- |
| `src/main.cpp` | Interactive input and word-frequency demonstration |
| `src/transformer/tokenizer.cpp` | Input normalization, tokenization, and dataset loading |
| `src/transformer/vectorizer.cpp` | Vocabulary construction, term frequency, and preliminary IDF logic |
| `src/transformer/binary.cpp` | Binary serialization of vocabulary and IDF data |
| `src/dataset/dataset.json` | Intent labels and command examples |
| `include/` | Project headers and bundled JSON dependency |
| `CMakeLists.txt` | Build configuration |

## Limitations and next steps

- **Consistent tokenization:** Apply the same normalization to the dataset and user input, including punctuation handling. Currently, `open,firefox` remains a single token.
- **Correct IDF calculation:** Count documents correctly, reset document-frequency counts per term, and match complete tokens. Store IDF values by word or vocabulary ID so equal weights do not overwrite or discard entries.
- **Feature vectors:** Combine TF and IDF into vectors aligned with vocabulary IDs.
- **Intent prediction:** Add a classification stage and evaluate it against examples outside the training dataset.
- **Model persistence:** Complete loading and error handling. The existing writer targets `binary/nlu_model.bin`, requires its parent directory to exist, and is not connected to `main()`.
- **Validation:** Add automated tests for tokenization, vocabulary construction, feature calculations, and invalid or missing datasets.

## Related project

[One](https://github.com/one-assist/One) — the assistant project this classifier is being developed for.
