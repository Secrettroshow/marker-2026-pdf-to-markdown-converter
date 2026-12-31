<p align="center"><img src="screenshots/logo.png" alt="Marker 2026 logo" width="96"></p>
<h1 align="center">Marker 2026</h1>
<p align="center">Open source PDF, Office and image to Markdown, JSON, HTML and chunks with layout, tables, equations and OCR</p>
<p align="center"><b>Marker 2026 2.2.1 — free download for Windows 10 and Windows 11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-Apache--2.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-2.2.1-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_marker-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Marker is an open source document converter from Datalab that turns PDFs, Office files and images into Markdown, JSON, HTML or RAG-ready chunks. The repository at github.com/datalab-to/marker holds 41,380 stars, 3,019 forks, 140 watchers and 120 open issues on 30 December 2026, was last pushed on 28 December, and the PyPI package marker-pdf reports version 2.2.1, released 27 November 2026. The code is licensed Apache 2.0, written in Python, and has been active since October 2023.

The pipeline is the reason people pick it. Marker reads the text layer of a born-digital PDF first, applies layout and reading-order models, rebuilds tables and pulls out images, formulas and code blocks, then sends only the awkward pages to a vision model: complex tables, equations, CJK text and scans. Running headers and footers are stripped, footnotes become superscripts, and the result is clean enough to drop into a vector store, a docs site or an agent pipeline.

Version 2.2.x added four conversion modes (no_ocr, fast, balanced, vllm) and a built-in web viewer, marker_gui, backed by a small REST server, marker_server. The viewer runs on localhost, shows layout and reading-order overlays page by page with stage timings, and needs no extra dependencies. This page covers the Windows x64 setup: prerequisites, install commands, the main flags, the benchmark numbers the project publishes, and a short FAQ.

## Screenshots

![OmniParseBench quality versus throughput chart from the Marker README: Marker vllm, Marker balanced, Marker fast and Marker no_ocr plotted against MinerU 2.5-Pro, PaddleOCR-VL-1.6, DeepSeek-OCR-2, docling and PP-StructureV3](screenshots/marker-2026-1.jpg)

![OmniParseBench headline score bar chart from the Marker README with Datalab API at 94.1, Chandra OCR 2 at 90.1, MinerU 2.5-Pro at 87.1, GLM-OCR at 81.5, docling at 67.5 and Tesseract-class tools near the bottom](screenshots/marker-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_marker-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Four conversion modes:** no_ocr uses the PDF text layer with in-process ONNX layout and makes zero OCR calls; fast is the CPU and Apple Silicon default with in-process Indra ONNX layout, reading order and OCR; balanced is the GPU default and routes only tables, math, non-Latin scripts and scans to the Surya 2.5 VLM; vllm runs the VLM on every page for maximum accuracy.
- **Input formats:** PDF, single images, PPTX, DOCX, XLSX, HTML and EPUB. Non-PDF formats need the extra dependencies from pip install marker-pdf[full].
- **Output formats:** Markdown with image links, HTML tables and LaTeX equations; a JSON tree of blocks with polygons and bounding boxes; HTML; and chunks, a flattened list of top-level blocks with full HTML for RAG. Metadata carries a computed table of contents and per-page stats.
- **Layout and reading order:** Pages are split into typed blocks (SectionHeader, Text, Table, Figure, Caption, Footnote, Form, Equation, Handwriting, Code and more) with section hierarchy, so multi-column pages and mixed layouts come out in the right reading order.
- **Tables, equations and forms:** Tables are rebuilt from cell structure and emitted as HTML tables, including colspan and rowspan. Display math becomes LaTeX, inline math becomes LaTeX in balanced mode, and forms are extracted as typed blocks.
- **Image extraction:** Figures and pictures are saved next to the output and linked from the Markdown. Pass --disable_image_extraction to skip them, or combine that with --use_llm to replace images with model-written descriptions.
- **LLM boost:** The --use_llm flag hands the document to a language model to merge tables across pages, fix inline math and format complex tables. Supported services are Gemini, Google Vertex, Claude, OpenAI-compatible endpoints, Azure OpenAI, OpenRouter and local Ollama, with an optional --block_correction_prompt for custom output rules.
- **Batch conversion and resume:** marker converts a whole folder with --workers, --skip_existing, --max_files and --recursive. Multi-machine runs split the file list with --num_chunks and --chunk_idx. Workers share a single inference server and concurrency is budgeted automatically.
- **Python API:** PdfConverter, TableConverter and OCRConverter are importable. A short script builds the model dict once, converts a file and pulls text plus image dicts out of the rendered result, and blocks can be walked programmatically through the document tree.
- **Local viewer and REST server:** marker_gui --port 8000 opens an interactive viewer where you drop in documents and inspect layout, text lines, reading order, stage timings and Markdown, HTML, chunks or JSON output per page. marker_server --port 8001 serves the same page plus a REST API at /marker and /marker/upload.
- **Agent skill bundle:** Version 2.2 added a bundled SKILL.md for coding agents. marker_single --skill prints it, and --install_skill PATH writes it into a skills directory such as .agents/skills.
- **Published benchmarks:** The project reports OmniParseBench, 16,288 pass/fail tests across 2,937 pages in 92 languages, plus olmOCR-bench. balanced scores 80.5 at 16.9 pages per second on GPU, vllm 85.9 at 4.5, fast 78.6 at 23.6 on CPU, and no_ocr 57.0 pages per second with no OCR calls.

## What's new in 2.2.1

- **Four conversion modes**
- **Input formats**
- **Output formats**
- **Layout and reading order**

## How to install

1. Install Python 3.12 x64 from python.org and create a virtual environment: python -m venv marker-venv, then activate it with marker-venv\Scripts\activate.
2. Install the package: pip install marker-pdf. Add the full extras with pip install "marker-pdf[full]" if you need DOCX, PPTX, XLSX, HTML or EPUB input.
3. Pick an inference backend. For CPU or Apple Silicon grab a release build of llama.cpp and put llama-server on PATH. For NVIDIA GPUs install Docker Desktop with the NVIDIA Container Toolkit; Surya starts its vLLM server on first use.
4. Convert one file: marker_single C:\docs\paper.pdf --output_dir out. On a CPU machine the fast mode is chosen for you; on CUDA it picks balanced. Add --mode no_ocr for text-layer-only runs and --stdout to pipe Markdown into another tool.
5. Convert a folder: marker C:\docs --output_dir out --skip_existing. Raise --workers for throughput, and split work across machines with --num_chunks and --chunk_idx.
6. Choose the output with --output_format markdown, json, html or chunks, restrict pages with --page_range "0,5-10,20", and force re-OCR of bad scans with --force_ocr or --strip_existing_ocr.
7. For better tables and math, export GOOGLE_API_KEY (or configure Ollama, Claude, OpenAI, OpenRouter or Azure) and add --use_llm. Set --llm_service to the matching marker.services class.
8. Inspect results in the browser: marker_gui --port 8000 for the viewer, or marker_server --port 8001 for the viewer plus REST endpoints. Pass --keep_server on the CLI to reuse the inference server between runs.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 and Windows 11 x64; the same package installs on macOS and Linux | Windows 11 x64 |
| Python | Python 3.10 or newer (pyproject pins >=3.10,<4); a venv keeps the dependencies separate from other projects | Python 3.12 x64 |
| Memory (RAM) | 8 GB is enough for CPU-only conversion of ordinary PDFs at one worker | 16 GB or more for batch runs and LLM-assisted mode |
| Disk Space | Around 2 GB for the Python packages plus 2 to 3 GB of downloaded model weights | 10 GB free for weights, output folders and extracted images |
| GPU | Optional. balanced and vllm modes want an NVIDIA GPU with CUDA; fast and no_ocr run on CPU or Apple Silicon with no GPU | NVIDIA card with 8 GB VRAM or more for vllm mode |
| Inference backend | GPU vllm mode needs Docker plus the NVIDIA Container Toolkit; CPU and Apple Silicon use the llama-server binary from llama.cpp | Docker Desktop with GPU passthrough, or llama.cpp release build on PATH |
| Network | Needed once to install packages and download weights; offline conversion works after that | A fast connection for the first model download |

## Compatibility

- Package marker-pdf 2.2.1 on PyPI, released 27 November 2026; changelog entry requires surya-ocr 0.24 and indra-ocr 1.2.0
- Repository datalab-to/marker: 41,380 stars, 3,019 forks, 140 watchers, 120 open issues, about 39 contributors on 30 December 2026
- Created 30 October 2023, last push 28 December 2026, default branch master, not archived, language Python
- Code license Apache 2.0; model weights use a modified AI Pubs Open Rail-M license, free for research, personal use and startups under 5M USD
- Python >=3.10,<4; torch and streamlit are no longer dependencies as of 2.2.1
- Default mode by device: balanced on CUDA GPUs, fast on CPU and Apple Silicon MPS
- Backends: vLLM in Docker for NVIDIA GPUs, llama.cpp llama-server for CPU and Apple Silicon; an external server can be used with SURYA_INFERENCE_URL
- Viewer and REST server: marker_gui, marker_server; legacy Streamlit UI available with --streamlit
- Stack: Python, surya-ocr, indra-ocr, pdftext, pydantic, FastAPI and uvicorn for the server
- Example documents and rendered Markdown and JSON are kept in the repository's data/examples folder

## FAQ

<details>
<summary>Is Marker free?</summary>

The code is Apache 2.0, so it costs nothing to use, including commercially. The model weights are different: they ship under a modified AI Pubs Open Rail-M license, free for research, personal use and companies under 5M USD in funding or revenue. Larger commercial use needs a license from Datalab.

</details>

<details>
<summary>Does it need a GPU?</summary>

No. The fast mode is the CPU and Apple Silicon default and does layout, reading order and OCR in process with ONNX models. no_ocr is even lighter because it only reads the PDF text layer. A GPU helps balanced and vllm modes, where the Surya 2.5 vision model does the heavy lifting.

</details>

<details>
<summary>Which mode should I pick?</summary>

Start with the default: balanced on a CUDA GPU, fast on CPU. Use no_ocr for large clean born-digital PDFs where speed matters most, and vllm when accuracy on degraded scans, handwriting or dense equations is worth the slower throughput.

</details>

<details>
<summary>What file types can it convert?</summary>

PDF and images out of the box. PPTX, DOCX, XLSX, HTML and EPUB need the extras from pip install marker-pdf[full].

</details>

<details>
<summary>Can it output JSON for a RAG pipeline?</summary>

Yes. --output_format json gives a page-by-page tree of blocks with polygons, bounding boxes, section hierarchy and base64 images. --output_format chunks flattens top-level blocks with their full HTML, which is the usual pick for chunking into a vector store.

</details>

<details>
<summary>What does --use_llm add?</summary>

An optional second pass with a language model that merges tables across pages, cleans inline math, formats tables and fills forms. It works with Gemini, Vertex, Claude, OpenAI-compatible endpoints, Azure, OpenRouter and local Ollama, and costs tokens on whichever provider you choose.

</details>

<details>
<summary>Where do the model weights come from?</summary>

They are downloaded on first run from Hugging Face. Surya handles OCR and layout, Indra ONNX handles the CPU layout and reading order path. After that download the tool runs offline.

</details>

<details>
<summary>How do I see what was detected on a page?</summary>

Run marker_gui --port 8000 and open http://localhost:8000. The viewer shows layout blocks, text lines, reading order, stage timings and rendered Markdown, HTML, chunks and JSON page by page across the conversion modes.

</details>

<details>
<summary>Can I call it from Python?</summary>

Yes. Import PdfConverter, create the artifact dict with create_model_dict, convert a path, and use text_from_rendered to get the text, metadata and images. TableConverter and OCRConverter are available for single-purpose runs.

</details>

<details>
<summary>Can I use it in a coding agent?</summary>

The package bundles a SKILL.md. marker_single --skill prints it; marker_single --install_skill .agents/skills installs it where agent frameworks look for skills.

</details>

<details>
<summary>Why is the accuracy worse on some scanned PDFs?</summary>

Scanned pages with no useful text layer depend on OCR. Try --force_ocr to re-OCR every page, --strip_existing_ocr if the embedded OCR text is garbage, or vllm mode for the strongest vision model. Garbled output after that is usually a bad scan rather than a model problem.

</details>

<details>
<summary>Where did the screenshots come from?</summary>

Both images are benchmark charts published in the project's own README on GitHub: the quality versus throughput frontier on OmniParseBench, and the headline score bar chart. Marker is a command line and Python tool, so there is no application window; the charts show what the tool is measured on.

</details>

<details>
<summary>Where can I download Marker 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the Marker 2026 2.2.1 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: marker 2026 free download, marker 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_marker-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the Apache-2.0 License. Copyright (c) 2026 Vik Paruchuri.
