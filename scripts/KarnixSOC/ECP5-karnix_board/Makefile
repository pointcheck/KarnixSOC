RAMPROG = karnix_bootloader
#RAMPROG = karnix_monitor
#RAMPROG = karnix_xip_test
#RAMPROG = karnix_tetriscv
#RAMPROG = karnix_cga_test

TARGET = ECP5_45F


ifeq ($(TARGET),ECP5_25F)
    export RAMSIZE = 73728
    export ICACHESIZE = 2048
    export DCACHESIZE = 2048
    export ECP5_GRADE = 8
    export ECP5_SIZE = 25k
    export ECP5_CHIP = CABGA256
    export ECP5_CONFIG = karnix_v1_cabga256.lpf
else
ifeq ($(TARGET),ECP5_45F)
    export RAMSIZE = 73728
    export ICACHESIZE = 4096
    export DCACHESIZE = 4096
    export ECP5_GRADE = 8
    export ECP5_SIZE = 45k
    export ECP5_CHIP = CABGA256
    export ECP5_CONFIG = karnix_v2_cabga256.lpf
else
    $(error TARGET should be set to one of: ECP5_25F or ECP5_45F)
endif
endif

VERILOG += ../../../KarnixSOCTopLevel.v
VERILOG += ../../../src/main/verilog/TMDS_encoder.sv ../../../src/main/verilog/OBUFDS.sv
#VERILOG += ../../../src/main/verilog/usb_hid_host.v ../../../src/main/verilog/usb_hid_host_rom.v
#VERILOG += ../../../src/main/verilog/usbf_crc16.v

export HEXFILE = KarnixSOCTopLevel_random-$(ECP5_SIZE).hex
export HEXFILE_TEST = src/main/c/karnix/karnix_xip_test/build/karnix_xip_test.hex


generate: ../../../KarnixSOCTopLevel_random-$(ECP5_SIZE).hexx ../../../font8x16x256.hex
	(cd ../../..; sbt "runMain vexriscv.demo.KarnixSOCVerilog")

sim:
	(cd ../../..; sbt "runMain vexriscv.demo.KarnixSOCSim")

hexx2bin: hexx2bin.c
	cc -o $@ $^

../../../font8x16x256.hex: koi8-r-8x16.bin
	objcopy -I binary -O ihex $^ $@


../../../KarnixSOCTopLevel_random-$(ECP5_SIZE).hexx: hexx2bin
	ecpbram -g ../../../KarnixSOCTopLevel_random-$(ECP5_SIZE).hexx -w 32 -d `expr $(RAMSIZE) \* 256`
	./hexx2bin < ../../../KarnixSOCTopLevel_random-$(ECP5_SIZE).hexx > ../../../KarnixSOCTopLevel_random-$(ECP5_SIZE).bin
	objcopy -v -O ihex -I binary --set-start 0x80000000 --change-addresses 0x80000000 ../../../KarnixSOCTopLevel_random-$(ECP5_SIZE).bin ../../../KarnixSOCTopLevel_random-$(ECP5_SIZE).hex

../../../KarnixSOCTopLevel.v :
	(cd ../../..; sbt "runMain vexriscv.demo.KarnixSOCVerilog")


../../../src/main/c/karnix/$(RAMPROG)/build/$(RAMPROG).hexx:
	(cd ../../../src/main/c/karnix/$(RAMPROG); $(MAKE) ram)


../../../KarnixSOCTopLevel.v*.bin: ../../../src/main/c/karnix/$(RAMPROG)/build/$(RAMPROG).hexx


bin/KarnixSOCTopLevel-$(ECP5_SIZE).json : ${VERILOG} ../../../KarnixSOCTopLevel.v*.bin
	mkdir -p bin
	yosys -l yosys.log -v2 -p "synth_ecp5 -abc9 -top KarnixSOCTopLevel -json bin/KarnixSOCTopLevel-$(ECP5_SIZE).json" ${VERILOG}

bin/KarnixSOCTopLevel_random-$(ECP5_SIZE).config : $(ECP5_CONFIG) bin/KarnixSOCTopLevel-$(ECP5_SIZE).json
	nextpnr-ecp5 -l nextpnr.log -r --speed $(ECP5_GRADE) --$(ECP5_SIZE) --parallel-refine --lpf $(ECP5_CONFIG) --placed-svg bin/KarnixSOCTopLevel-$(ECP5_SIZE)_placed.svg --package $(ECP5_CHIP) --json bin/KarnixSOCTopLevel-$(ECP5_SIZE).json --textcfg $@ 

bin/KarnixSOCTopLevel-$(ECP5_SIZE).config: bin/KarnixSOCTopLevel_random-$(ECP5_SIZE).config ../../../src/main/c/karnix/$(RAMPROG)/build/$(RAMPROG).hexx ../../../KarnixSOCTopLevel_random-$(ECP5_SIZE).hexx
	ecpbram -v -i bin/KarnixSOCTopLevel_random-$(ECP5_SIZE).config -o bin/KarnixSOCTopLevel-$(ECP5_SIZE).config -f ../../../KarnixSOCTopLevel_random-$(ECP5_SIZE).hexx -t ../../../src/main/c/karnix/$(RAMPROG)/build/$(RAMPROG).hexx

bin/KarnixSOCTopLevel-$(ECP5_SIZE)-$(RAMPROG).bit : bin/KarnixSOCTopLevel-$(ECP5_SIZE).config
	ecppack --svf bin/KarnixSOCTopLevel-$(ECP5_SIZE).svf  bin/KarnixSOCTopLevel-$(ECP5_SIZE).config bin/KarnixSOCTopLevel-$(ECP5_SIZE)-$(RAMPROG).bit

compile : bin/KarnixSOCTopLevel-$(ECP5_SIZE)-$(RAMPROG).bit

prog : bin/KarnixSOCTopLevel-$(ECP5_SIZE)-$(RAMPROG).bit
	openFPGALoader bin/KarnixSOCTopLevel-$(ECP5_SIZE)-$(RAMPROG).bit

clean :
	rm -f bin/* ../../../KarnixSOCTopLevel* ../../../font8x16x256.hex *.log

gdb:
	$(GDB) -b 115200 -ex "set debug remote 1" -ex "target remote /dev/ttyUSB0" ../../../src/main/c/karnix/$(RAMPROG)/build/$(RAMPROG).elf 


