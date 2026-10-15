from datetime import datetime, timedelta

# ano, mes, dia (tbm aceita hora junto)
nascimento = datetime(2004, 4, 21)

# tempo a adicionar
tempo = timedelta(seconds=1_000_000_000)

# soma e subtrai
fim = nascimento + tempo

print(fim)
print(f"{fim.day}/{fim.month}/{fim.year} às {fim.hour}:{fim.minute}:{fim.second}")