all: calc figcomp

figcomp: figcomp/*
	$(MAKE) -C figcomp all

calc: src/* assets-fx/*
	fxsdk build-fx
link: calc
	fxlink -s Fig.g1a