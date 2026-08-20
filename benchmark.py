import os
import subprocess

import editdistance
import evaluate

SRC_DIR = "data/test/src"
PREDS_DIR = "preds"

bleu_metric = evaluate.load("bleu")


def calculate_bleu(reference_text, generated_text):
    results = bleu_metric.compute(
        predictions=[generated_text], 
        references=[[reference_text]]
    )
    return results['bleu']


def calculate_edit_similarity(reference_text, generated_text):
    max_len = max(len(reference_text), len(generated_text))
    if max_len == 0:
        return 1.0
        
    distance = editdistance.eval(reference_text, generated_text)
    return 1.0 - (distance / max_len)


def check_compilability(file_path):
    cmd = ["gcc", file_path, "-o", os.devnull, "-lm"]
    result = subprocess.run(cmd, capture_output=True, check=False)
    return result.returncode == 0


if __name__ == "__main__":
    src_files = [f for f in os.listdir(SRC_DIR) if f.endswith(".c")]
    total_bleu = 0.0
    total_edit_sim = 0.0
    compilable_count = 0
    total_files = len(src_files)
    
    for src_name in src_files:
        src_path = os.path.join(SRC_DIR, src_name)
        pred_path = os.path.join(PREDS_DIR, src_name)
        
        if not os.path.exists(pred_path):
            print(f"Missing prediction for {src_name}")
            total_files -= 1
            continue
            
        with open(src_path, 'r', encoding="utf-8") as f:
            reference_source = f.read()
            
        with open(pred_path, 'r', encoding="utf-8") as f:
            generated_src = f.read()

        bleu_score = calculate_bleu(reference_source, generated_src)
        edit_sim = calculate_edit_similarity(reference_source, generated_src)
        
        total_bleu += bleu_score
        total_edit_sim += edit_sim
        
        is_compilable = check_compilability(pred_path)
        if is_compilable:
            compilable_count += 1
            
        print(f"{src_name} - BLEU: {bleu_score:.4f} | Edit Sim: {edit_sim:.4f} | Compilable: {is_compilable}")
        
    print(f"\nAverage BLEU Score: {total_bleu / total_files:.4f}")
    print(f"Average Edit Similarity: {total_edit_sim / total_files:.4f}")
    print(f"Compilation Pass Rate: {(compilable_count / total_files) * 100:.2f}% ({compilable_count}/{total_files})")
