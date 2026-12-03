# Zero bytes between code sections in 0x00100000-0x00311740 (data_units.tsv row: start, end).
# Each is the alignment padding before the next unit or function (most units start on 8 bytes),
# or the 28 zero bytes before _start (0x10001c). Each ".data.<address>" section is linked at
# that address; see notes/data.md.

    .section .data.00100000, "aw"	# image start -> unit 0010001c
    .space 28

    .section .data.00175590, "aw"	# unit 00171e58 -> fn 001755a4
    .space 20

    .section .data.002f3cd4, "aw"	# unit 002f3490 -> unit 002f3cd8
    .space 4

    .section .data.002f45ec, "aw"	# unit 002f44e8 -> unit 002f45f0
    .space 4

    .section .data.002f483c, "aw"	# unit 002f4820 -> unit 002f4840
    .space 4

    .section .data.002f4a1c, "aw"	# unit 002f49c0 -> unit 002f4a20
    .space 4

    .section .data.002f6524, "aw"	# unit 002f5c70 -> unit 002f6528
    .space 4

    .section .data.002f6694, "aw"	# unit 002f6528 -> unit 002f6698
    .space 4

    .section .data.002fd15c, "aw"	# unit 002fb928 -> unit 002fd160
    .space 4

    .section .data.003051c8, "aw"	# unit 00305168 -> unit 00305200
    .space 56

    .section .data.00305fac, "aw"	# unit 00305f18 -> unit 00305fb0
    .space 4

    .section .data.003064e4, "aw"	# unit 00306058 -> unit 003064e8
    .space 4

    .section .data.003065fc, "aw"	# unit 00306580 -> unit 00306600
    .space 4

    .section .data.00306e44, "aw"	# unit 00306698 -> unit 00306e48
    .space 4

    .section .data.00308934, "aw"	# unit 00308730 -> unit 00308938
    .space 4

    .section .data.003094b4, "aw"	# unit 00308f00 -> unit 003094b8
    .space 4

    .section .data.0030dd6c, "aw"	# unit 0030d820 -> unit 0030dd70
    .space 4

    .section .data.0030eacc, "aw"	# unit 0030dd70 -> unit 0030ead0
    .space 4

    .section .data.0030ee84, "aw"	# unit 0030ee00 -> unit 0030ee88
    .space 4

    .section .data.0030f054, "aw"	# unit 0030ef20 -> unit 0030f058
    .space 4

    .section .data.0030f0bc, "aw"	# unit 0030f068 -> unit 0030f0c0
    .space 4

    .section .data.0030f23c, "aw"	# unit 0030f128 -> unit 0030f240
    .space 4

    .section .data.0030f4dc, "aw"	# unit 0030f290 -> unit 0030f4e0
    .space 4

    .section .data.0030f61c, "aw"	# unit 0030f548 -> unit 0030f620
    .space 4

    .section .data.0030ffd4, "aw"	# unit 0030ff58 -> unit 0030ffd8
    .space 4

    .section .data.00310954, "aw"	# unit 00310048 -> unit 00310958
    .space 4

    .section .data.0031098c, "aw"	# unit 00310958 -> unit 00310990
    .space 4

    .section .data.00310f34, "aw"	# unit 00310990 -> unit 00310f38
    .space 4

    .section .data.003112fc, "aw"	# unit 00310fe0 -> unit 00311300
    .space 4

    .section .data.0031142c, "aw"	# unit 00311368 -> unit 00311430
    .space 4

    .section .data.00311724, "aw"	# unit 00311530 -> unit 00311740
    .space 28
