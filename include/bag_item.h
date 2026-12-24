/* In the original, everything about the bag was one long file with this function at its top. The compiler has to have seen it:
 * it then knows which registers a call leaves alone. */
/* 0 = there is no such place. The high byte is how far the list has been moved up. */
static Item *bag_item(u16 place) {
    if ((place & 0xff) >= 10) {
        return 0;
    }
    return &g_bag[(place & 0xff) + (place >> 8)];
}
