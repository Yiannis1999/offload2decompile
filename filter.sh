# Currently unsupported features
pattern='\b\d+\.\d*([eE][+-]?\d+)?[lL]\b' # long doubles
pattern+='|(^|[\s=,({;])L"(\\.|[^"\\])*"' # wide strings
pattern+='|complex\.h'
pattern+='|tgmath'
pattern+='|sigaction'

for file in data/train/src/*.c; do
  ../c-standardization-tools/size-check "$file" # initializers > 256 bytes
  if [ $? -eq 1 ]; then
    echo "Removing $file"
    rm -f "$file"
  elif grep -Pq "$pattern" "$file"; then
    echo "Removing $file"
    rm -f "$file"
  fi
done
