# Debugging log

**2026-12-07** E. Hazen

In principle the bug is fixed.  Mod to write the sums and
the BFI float to a binary file.  Still the data doesn't look correct.

Make a new python script `eric_dump2.py` and companion `read_eric_dump.c`
in the python folder.

Meanwhile, 

**2026-12-03** E. Hazen

Working on adding data dump for Ariane.  She would like the sums,
sum^2 and BFI output for 30s-1m of data.

Looking at `MiraImage::extract_sum()`.  It seems to extract the same
set of sums over and over across the number of frames.

Q:  do we check for the header anywhere?
<br>A:  yes, in extract_sums

Looking at the python `plot_rt_bfi_spi.py` for reference.

    N_FRAMES_PER_XFER = 24
    TILE_SIZE = [64, 60]
    FRAME_SIZE = [1600, 480]
    
    N_PIX = TILE_SIZE[0] * TILE_SIZE[1]
    N_TILES = int(FRAME_SIZE[0] * FRAME_SIZE[1] / N_PIX)
    N_BYTES_PER_XFER = int(4*N_FRAMES_PER_XFER*(2*N_TILES+2))

Then inside a loop over N_FRAMES_PER_XFER we have:

    # (skip over and check header)
    # Extract pixel sum and sum of squares
    indices_sum = np.arange(0, 2 * N_TILES, 2) + 2 + iframe * (2 * N_TILES + 2)
    # the arange is just [ 0, 2, 4... 2*NTILES-1 ]
    # plus offset 2/3 + frame * (2 * N_TILES + 2)

    indices_sq_sum = np.arange(0, 2 * N_TILES, 2) + 3 + iframe * (2 * N_TILES + 2)
    
    pix_sum_array = rawdat[indices_sum]
    pix_sq_sum_array = rawdat[indices_sq_sum]
