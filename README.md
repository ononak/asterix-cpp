# asterix-cpp
C++ ASTERIX encoder and decoder, starting with EUROCONTROL CAT 048 edition 1.32.

I048/020 encoding supports the base descriptor and extensions 1-5. Missing earlier
extensions are encoded with zero fields when a later extension is present.

I048/040 polar position values use meters for `rho_m` and degrees for
`theta_degrees`. The encoder and decoder convert them to and from the ASTERIX
wire representation.
