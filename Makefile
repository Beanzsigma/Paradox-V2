# PROS V5 kernel build rules are supplied by the PROS CLI.
# Run `pros c apply` from the PROS terminal to generate common.mk and apply the
# selected kernel template, then use the standard `pros make` / `pros upload` commands.
-include common.mk

.PHONY: all
all:
	@if [ ! -f common.mk ]; then echo "Run the PROS CLI to apply the V5 kernel template first."; exit 1; fi
	@$(MAKE) -f common.mk all
