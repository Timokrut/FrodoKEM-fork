1) A:
Создаем ключи 
pk, sk = keypair()
публикуем pk

2) B:
берем pk от A
генерируем шифртекст и общий секретный ключ
ciphertext, shared_secret = encaps(pk)
отправляем ciphertext

3) A: 
с помощью нашего секретного ключа и полученного шифртекста получаем общий секретный ключ - они должны совпасть с общим секретным ключем B
shared_secret2 = decaps(ciphertext, sk)
shared_secret2 = shared_secret

4) Далее этот обший ключ используем как ключ в AES (например)