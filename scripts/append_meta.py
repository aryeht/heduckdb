import os
import sys

def append_duckdb_metadata(file_path, platform, duckdb_version, extension_version="0.0.1"):
    def pad32(s):
        return s.encode('utf-8').ljust(32, b'\x00')

    # Fields 1-8 (32 bytes each)
    # Field 8: Magic Value
    # Field 7: Platform
    # Field 6: DuckDB Version
    # Field 5: Extension Version
    # Field 4: ABI Metadata
    # Fields 1-3: Reserved
    
    fields = [
        b'\x00' * 32, # Field 1
        b'\x00' * 32, # Field 2
        b'\x00' * 32, # Field 3
        pad32("CPP"), # Field 4
        pad32(extension_version), # Field 5
        pad32(duckdb_version),    # Field 6
        pad32(platform),          # Field 7
        pad32("4")                # Field 8 (Magic)
    ]

    metadata = b"".join(fields)
    
    # Signature is 256 bytes (Null for unsigned)
    signature = b'\x00' * 256

    footer = metadata + signature

    with open(file_path, "ab") as f:
        f.write(footer)
    
    print(f"Successfully appended 512-byte footer to {file_path}")

if __name__ == "__main__":
    if len(sys.argv) < 4:
        print("Usage: python append_meta.py <file> <platform> <duckdb_ver>")
        sys.exit(1)
    append_duckdb_metadata(sys.argv[1], sys.argv[2], sys.argv[3])
