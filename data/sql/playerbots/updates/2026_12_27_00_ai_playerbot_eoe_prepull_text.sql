DELETE FROM ai_playerbot_texts WHERE name IN ('eoe_prepull_use_iris');
DELETE FROM ai_playerbot_texts_chance WHERE name IN ('eoe_prepull_use_iris');

INSERT INTO ai_playerbot_texts
    (id, name, text, say_type, reply_type, text_loc1, text_loc2, text_loc3, text_loc4, text_loc5, text_loc6, text_loc7, text_loc8)
VALUES
    (30023, 'eoe_prepull_use_iris', 'Malygos needs no countdown. Use the Focusing Iris, the bots get ready while he flies in', 0, 0, '말리고스는 초읽기가 필요 없습니다. 집중의 눈동자를 사용하면 그가 날아오는 동안 봇들이 준비합니다', 'Pas de compte à rebours pour Malygos. Utilisez l''iris de focalisation, les bots se préparent pendant qu''il arrive', 'Malygos braucht keinen Countdown. Benutzt die fokussierende Iris, die Bots machen sich bereit, während er heranfliegt', '玛里苟斯不需要倒计时。使用聚焦之虹，机器人会在他飞过来时做好准备', '瑪里苟斯不需要倒數。使用聚源虹膜，機器人會在他飛過來時做好準備', 'Malygos no necesita cuenta atrás. Usad el iris de enfoque, los bots se preparan mientras llega volando', 'Malygos no necesita cuenta atrás. Usen el iris de enfoque, los bots se preparan mientras llega volando', 'Для Малигоса отсчёт не нужен. Используйте Радужное Средоточие, боты подготовятся, пока он летит');

INSERT INTO ai_playerbot_texts_chance (name, probability) VALUES
    ('eoe_prepull_use_iris', 100);
