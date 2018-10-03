<?php


function sendPushNotification($data){
  $serverKey = 'AIzaSyD-GgbzjQqzQIzsHZ3IOZuKb-tO_4kMFII';
  $url = 'https://fcm.googleapis.com/fcm/send';
  $options = array(
        'http' => array(
          'header'  => "Content-type: application/json\r\nAuthorization: key=".$serverKey."\r\n",
          'method'  => 'POST',
          'content' => json_encode($data)
        )
  );
  $context  = stream_context_create($options);
  $result = file_get_contents($url, false, $context);
  if ($result === FALSE) { return "ERROR"; }
  //var_dump($result);
  return $result;
}
?>
