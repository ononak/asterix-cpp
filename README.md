# asterix-cpp
C++ ASTERIX encoder and decoder, starting with EUROCONTROL CAT 048 edition 1.32.

I048/020 encoding supports the base descriptor and extensions 1-5. Missing earlier
extensions are encoded with zero fields when a later extension is present.

I048/040 polar position values use meters for `rho_m` and degrees for
`theta_degrees`. The encoder and decoder convert them to and from the ASTERIX
wire representation.

I048/050 and I048/070 support Mode-2 and Mode-3/A code encoding and decoding.
I048/090 supports Flight Level encoding and decoding; `FlightLevel::flight_level_ft` stores the
value in feet.
I048/220 supports 24-bit aircraft address encoding and decoding.
I048/240 supports eight-character aircraft identification encoding and decoding using the ICAO
six-bit character set (uppercase letters, digits, and spaces).
