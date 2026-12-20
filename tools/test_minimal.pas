PROCEDURE
      s26finish_part (packet_ptr : tsp1_packet_ptr;
            VAR finish_part      : tsp1_part);
 
VAR
      i        : tsp00_Int4;
      len      : tsp00_Int4;
      segm_ptr : tsp1_segment_ptr;
 
BEGIN
len := s26partlen (finish_part) - sizeof (finish_part.sp1p_part_header);
IF  len > finish_part.sp1p_buf_size
THEN
    sp26abort('x', len, 0)
ELSE
    BEGIN
    FOR i := finish_part.sp1p_buf_len + 1 TO len DO
        finish_part.sp1p_buf [i] := csp_undef_byte;
    END;
(*ENDIF*) 
END;
