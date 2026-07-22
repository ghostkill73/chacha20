#!/usr/bin/env python3
 
def to32(x: int) -> int:
    return x & 0xFFFFFFFF

def LROT32(x: int, bits: int) -> int:
    return to32((x << bits) | (x >> (32 - bits)))

def test_lrot32() -> None:
    a = 10
    b = 2
    expected = 40

    result = LROT32(a, b)

    print(f"[a]10        = {a}")
    print(f"[a]2         = {bin(a)}")
    print(f"b            = {b}")
    print(f"[expected]10 = {expected}")
    print(f"[expected]2  = {bin(expected)}")
    print(f"a <<< b      = {result}")

    if result == expected:
        print("success")
    else:
        print("error")

"""

Γ = { 0x01, 0xab, 0xcd, 0xef }
X = 0xefcdab01

    01 ab cd ef
    -----------
a | 00 00 00 01 -> Γ[0]
b | 00 00 ab 00 -> Γ[1] << 8
c | 00 cd 00 00 -> Γ[2] << 16
d | ef 00 00 00 -> Γ[3] << 24
OR  -----------
    ef cd ab 01

X = (Γ[0]) | (Γ[1] << 8) | (Γ[2] << 16) | (Γ[3] << 24)

"""
def test_le_bits() -> None:
    gamma = [ 0x01, 0xab, 0xcd, 0xef ]
    expected = 0xefcdab01

    a = to32(gamma[0])
    b = to32(gamma[1] << 8)
    c = to32(gamma[2] << 16)
    d = to32(gamma[3] << 24)
    result = a | b | c | d

    print(f"Γ       = {a:#010x}")
    print(f"Γ << 8  = {b:#010x}")
    print(f"Γ << 16 = {c:#010x}")
    print(f"Γ << 24 = {d:#010x}")
    print()
    print(f"Γ       = {a:#010x}")
    print(f"X       = {result:#010x}")

    if result == expected:
        print("success")
    else:
        print("error")

# test_lrot32()
test_le_bits()
