program = wifi_login.c

wifi: $(program)
	cc -O3 $(program) -o wifi
