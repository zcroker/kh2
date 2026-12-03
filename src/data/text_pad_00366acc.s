# Zero bytes between code sections in 0x00366acc-0x00366c10 (data_units.tsv row: start, end).
# Each is the alignment padding before the next unit or function (most units start on 8 bytes),
# or the 28 zero bytes before _start (0x10001c). Each ".data.<address>" section is linked at
# that address; see notes/data.md.

    .section .data.00366acc, "aw"	# fn 003669c8 -> unit 00366ad0
    .space 4

    .section .data.00366c0c, "aw"	# unit 00366ad0 -> unit 00366c10
    .space 4
