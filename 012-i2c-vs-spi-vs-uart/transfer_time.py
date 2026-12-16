"""Time to send one 128x64 OLED frame (1024 bytes), ideal bus, no command overhead."""
BYTES = 128 * 64 // 8

def ms(bits_per_byte, hz):
    return BYTES * bits_per_byte / hz * 1000

print(f"UART 115200 8N1 : {ms(10, 115_200):7.2f} ms")     # start + 8 data + stop
print(f"I2C  100 kHz    : {ms(9, 100_000):7.2f} ms")      # 8 data + ACK
print(f"I2C  400 kHz    : {ms(9, 400_000):7.2f} ms")
print(f"SPI  10 MHz     : {ms(8, 10_000_000):7.2f} ms")   # data bits only
