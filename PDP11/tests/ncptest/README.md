This is a unit test for the pdp11_imp.c interface (LH-DH/11) connecting to an H316 IMP over UDP.

Build the PDP11 and H316, so that binaries for these are in ``../../BIN``. Then, run the test with

```bash
./startimp.sh &
../../../BIN/pdp11 ncptest.ini
```

This is a work in progress. Currently, all it does it send a discard message to the IMP and
receive whatever the IMP sends. The expected response is an RFNM.

The PDP-11 test program (``ncptest.bin``) is written in MACRO11. Two utilities are required to
re-create it:
- [MACRO-11 assembler](https://github.com/j-hoppe/MACRO11)
- [``.obj`` to ``.bin`` converter](https://github.com/AK6DN/obj2bin)

To rebuild it, run ``make``