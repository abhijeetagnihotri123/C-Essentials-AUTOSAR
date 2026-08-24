extern int main(void);

void Reset_Handler(void);

__attribute__((section(".isr_vector")))
void (* const vector_table[])(void) =
{
    (void (*)(void)) (0x20010000), /* stack top (RAM end) */
    Reset_Handler
};

void Reset_Handler(void)
{
    main();
    while (1);
}
