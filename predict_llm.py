import json
import os
import subprocess
import time

from google import genai

BIN_DIR = "data/test/bin"
PRED_DIR = "preds_llm"

api_key = os.environ.get("GEMINI_API_KEY") or input("Enter Gemini API Key (or set GEMINI_API_KEY environment variable): ").strip()
client = genai.Client(api_key=api_key)


def disassemble_file(path):
    proc = subprocess.run(
        # Include both instructions and section contents
        ["objdump", "-s", "-d", "-M", "intel", str(path)],
        capture_output=True,
        text=True,
        check=True,
    )
    return proc.stdout


def decompile_with_gemini(disassembly, initial_delay=10.0, attempts=10):
    prompt = f"""\
Decompile the following objdump output to C.

<OBJDUMP>
{disassembly}
</OBJDUMP>

STRICT RULES:
- Do NOT include comments.
- Do NOT use macros.
- Do NOT omit literal suffixes (U, L, LL, F).
- Format using LLVM style without wrapping.
- Do NOT leave empty lines.
"""
    delay = initial_delay
    for attempt in range(attempts):
        try:
            resp = client.models.generate_content(
                model="gemini-3.5-flash",
                config=genai.types.GenerateContentConfig(
                    response_mime_type="application/json",
                    response_schema=genai.types.Schema(
                        type="OBJECT",
                        properties={"src": genai.types.Schema(type="STRING")},
                        required=["src"],
                    ),
                ),
                contents=prompt,
            )
            return json.loads(resp.text).get("src", "") + "\n"
        except Exception:
            if attempt >= attempts - 1:
                raise
            time.sleep(delay)
            delay *= 2


if __name__ == "__main__":
    os.makedirs(PRED_DIR, exist_ok=True)

    for bin_name in os.listdir(BIN_DIR):
        bin_path = os.path.join(BIN_DIR, bin_name)
        pred_path = os.path.join(PRED_DIR, f"{bin_name}.c")

        if os.path.exists(pred_path):
            print(f"Prediction already exists for {bin_name}")
            continue

        disassembly = disassemble_file(bin_path)
        generated_src = decompile_with_gemini(disassembly, bin_name)

        with open(pred_path, "w", encoding="utf-8") as f:
            f.write(generated_src)
        print(f"Generated prediction for {bin_name}")
