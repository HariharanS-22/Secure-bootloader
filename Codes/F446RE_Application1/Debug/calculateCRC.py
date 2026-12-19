
import zlib
import os

# Enter your firmware binary file path
file_path = "application1.bin"

try:
    with open(file_path, "rb") as firmware:
        data = firmware.read()

    crc32_value = zlib.crc32(data) & 0xFFFFFFFF

    print("Firmware File :", file_path)
    print("Firmware Size :", len(data), "bytes")
    print("CRC32         : 0x{:08X}".format(crc32_value))

except FileNotFoundError:
    print("Error: Firmware .bin file not found.")
