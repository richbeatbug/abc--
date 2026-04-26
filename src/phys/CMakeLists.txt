# Phys module CMakeLists.txt

#------------------------------------------------------------------------------
# Phys/Place
#------------------------------------------------------------------------------
abc_add_library(abc_phys OBJECT
    SOURCES
    src/phys/place/place.c
    src/phys/place/placeAnal.c
    src/phys/place/place_area.c
    src/phys/place/place_basic.c
    src/phys/place/place_com.c
    src/phys/place/place_constraint.c
    src/phys/place/place_costs.c
    src/phys/place/place_delay.c
    src/phys/place/place_detail.c
    src/phys/place/place_fill.c
    src/phys/place/place_flow.c
    src/phys/place/place_grid.c
    src/phys/place/place_group.c
    src/phys/place/place_io.c
    src/phys/place/place_loc.c
    src/phys/place/place_main.c
    src/phys/place/place_macro.c
    src/phys/place/place_move.c
    src/phys/place/place_net.c
    src/phys/place/place_pad.c
    src/phys/place/place_pins.c
    src/phys/place/place_plane.c
    src/phys/place/place_point.c
    src/phys/place/place_polygon.c
    src/phys/place/place_probe.c
    src/phys/place/place_propose.c
    src/phys/place/place_reduce.c
    src/phys/place/place_room.c
    src/phys/place/place_routability.c
    src/phys/place/place_shift.c
    src/phys/place/place_spec.c
    src/phys/place/place_target.c
    src/phys/place/place_trace.c
    src/phys/place/place_util.c
    src/phys/place/place_win.c
    src/phys/place/place_zui.c
)
