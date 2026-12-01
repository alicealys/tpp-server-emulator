-- query:mgstpp.players.create
create table if not exists `players`
(
	id									bigint unsigned	not null	auto_increment,
	account_id							bigint unsigned				 unique,
	session_id							char(32)		default null unique,
	login_password						char(128)		default null,
	last_update							datetime		default null,
	crypto_key							char(32)		default null,
	smart_device_id						char(128)		default null,
	currency							varchar(32)		default null,
	ex_ip								varchar(15)		default null,
	in_ip								varchar(15)		default null,
	ex_port								int unsigned	default 0,
	in_port								int unsigned	default 0,
	nat									int unsigned	default 0,
	creation_time						datetime        not null,
	security_challenge					boolean			not null default false,
	current_lock						bigint unsigned	 				default null,
	current_sneak_mode					int unsigned	not null		default 0,
	current_sneak_fob					bigint unsigned  				default null,
	current_sneak_player				bigint unsigned  				default null,
	current_sneak_wormhole_player_id 	bigint unsigned	 				default null,
	current_sneak_defender_id 			bigint unsigned	 				default null,
	current_sneak_deploy_id 			bigint unsigned	 				default null,
	current_sneak_platform				int unsigned	not null		default 0,
	current_sneak_status				int unsigned	not null		default 0,
	current_sneak_is_sneak				tinyint			not null		default 0,
	current_sneak_security_challenge 	tinyint			not null		default 0,
	current_sneak_start 				datetime,
	primary key (`id`),
	index current_sneak_player_index (current_sneak_player),
	index current_sneak_fob_index (current_sneak_fob),
	index current_sneak_wormhole_player_id_index (current_sneak_wormhole_player_id),
	index current_sneak_defender_id_index (current_sneak_defender_id),
	index current_sneak_deploy_id_index (current_sneak_deploy_id)
)
-- query:mgstpp.players.set_auto_increment
alter table `players` auto_increment = {};
-- query:mgstpp.player_records.create
create table if not exists `player_records`
(
	id							bigint unsigned	not null	auto_increment,
	player_id					bigint unsigned	not null,
	fob_grade					int not null	default 0,
	prev_fob_grade				int not null	default 0,
	fob_point					int not null	default 0,
	fob_rank					int not null	default 0,
	prev_fob_rank				int not null	default 0,
	insurance_end				datetime		default null,
	league_grade				int not null	default 0,
	prev_league_grade			int not null	default 0,
	league_rank					int not null	default 0,
	prev_league_rank			int not null	default 0,
	league_point				int not null	default 0,
	pf_point					int not null	default 0,
	pf_point_add				int not null	default 0,
	event_point					int not null	default 0,
	playtime					int not null	default 0,
	point						int not null	default 0,
	fob_defense_win				int not null	default 0,
	fob_defense_lose			int not null	default 0,
	fob_sneak_win				int not null	default 0,
	fob_sneak_lose				int not null	default 0,
	fob_deploy_emergency_count	int not null	default 0,
	has_fob						boolean not null	default 0,
	daily_last					datetime default null,
	daily_last_ack				datetime default null,
	league_last_ack				datetime default null,
	daily_total					int unsigned not null default 0,
	shield_date					datetime not null,
	event_id					bigint unsigned default null,
	event_offense_force			int unsigned not null default 0,
	event_defense_force			int unsigned not null default 0,
	event_security_level		int unsigned not null default 0,
	event_cumulative_grade		int unsigned not null default 0,
	event_last_update			datetime default null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	foreign key (`event_id`) references fob_events(`event_id`),
	unique (`player_id`),
	index fob_grade_index (fob_grade desc),
	index league_grade_index (league_grade desc)
)
-- query:mgstpp.player_records.update_fob_ranking
with ranked_players as (
	select
        player_id,
        player_rank as new_rank
	from event_rankings where event_id = 0
)
update player_records record
join ranked_players ranked_player on record.player_id = ranked_player.player_id
set record.fob_rank = ranked_player.new_rank;
-- query:mgstpp.player_records.update_league_ranking
with ranked_players as (
	select
        player_id,
        player_rank as new_rank
	from event_rankings where event_id = 15
)
update player_records record
join ranked_players ranked_player on record.player_id = ranked_player.player_id
set record.league_rank = ranked_player.new_rank;
-- query:mgstpp.player_records.fob_grade.check_index
select count(1) has_index from `information_schema`.`statistics` where table_schema='$database_name' and table_name='player_records' and index_name='fob_grade_index';
-- query:mgstpp.player_records.fob_grade.create_index
alter table `player_records` add index `fob_grade_index` (`fob_grade`)
-- query:mgstpp.player_data.create
create table if not exists `player_data`
(
	id							bigint unsigned	not null	auto_increment,
	player_id					bigint unsigned	not null,
	nuke_count					int unsigned default 0,
	nuke_destruct_count			int unsigned default 0,
	staff_count					int unsigned not null,
	staff_counts				varchar(64) default null,
	unit_counts					varchar(64) default null,
	unit_levels					varchar(64) default null,
	emblem						varchar(128) default null,
	motherbase					varchar(512) default null,
	resource_arrays				blob default null,
	staff_bin					mediumblob default null,
	local_gmp					int default 0,
	server_gmp					int default 0,
	loadout_gmp					int default 0,
	insurance_gmp				int default 0,
	injury_gmp					int default 0,
	cumulative_grade			int unsigned default 0,
	league_attack_item			int unsigned default 3,
	league_defense_item			int unsigned default 3,
	last_sync				 	datetime default null,
	last_resource_mining	 	datetime default null,
	last_resource_processing 	datetime default null,
	mb_coin						int unsigned default 0,
	client_resource_version 	bigint unsigned default 0,
	client_staff_version 		bigint unsigned default 0,
	server_resource_version 	bigint unsigned default 0,
	server_staff_version 		bigint unsigned default 0,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	unique (`player_id`),
	index nuke_count_index (nuke_count desc),
	index nuke_destruct_count_index (nuke_destruct_count desc)
)
-- query:mgstpp.items.create
create table if not exists `items`
(
	id                  bigint unsigned	not null	auto_increment,
	player_id           bigint unsigned	not null,
	item_id				int unsigned	not null,
	item_state			int unsigned	not null default 0,
	create_date			datetime        not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	unique key `unique_item_id` (`player_id`, `item_id`),
	index item_id_index (item_id)
)
-- query:mgstpp.player_follows.create
create table if not exists `player_follows`
(
	id                  bigint unsigned	not null	auto_increment,
	player_id	        bigint unsigned	not null,
	to_player_id	    bigint unsigned	not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	foreign key (`to_player_id`) references players(`id`),
	unique key `unique_player_follow` (`player_id`, `to_player_id`),
    check (`player_id` != `to_player_id`)
)
-- query:mgstpp.fobs.create
create table if not exists `fobs`
(
	id                  bigint unsigned	not null	auto_increment,
	player_id	        bigint unsigned	not null,
	fob_index			bigint unsigned	not null,
	platform_count		int	unsigned	not null default 0,
	security_rank		int unsigned	not null default 0,
	area_id	            int unsigned	not null default 0,
	cluster_param		blob					 default null,
	construct_param		int unsigned	not null default 0,
	create_date			datetime        not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`)
)
-- query:mgstpp.fobs.set_auto_increment
alter table `fobs` auto_increment = {};
-- query:mgstpp.sneak_results.create
create table if not exists `sneak_results`
(
	id                  	bigint unsigned		not null	auto_increment,
	attacker_id	        	bigint unsigned		not null,
	target_id	        	bigint unsigned		not null,
	fob_id					bigint unsigned		not null,
	fob_index				bigint unsigned		not null,
	is_win					tinyint unsigned	not null,
	platform				int unsigned 		not null,
	attack_gmp				int unsigned 		not null default 0,
	capture_staff_count		int unsigned 		not null default 0,
	injure_staff_count		int unsigned 		not null default 0,
	kill_staff_count		int unsigned 		not null default 0,
	capture_resource_count	int unsigned 		not null default 0,
	event_data				blob default null,
	event_log				blob default null,
	create_date				datetime not null,
	primary key (`id`),
	foreign key (`attacker_id`) references players(`id`),
	foreign key (`target_id`) references players(`id`),
	foreign key (`fob_id`) references fobs(`id`)
)
-- query:mgstpp.wormholes.create
create table if not exists `wormholes`
(
	id                  bigint unsigned	not null	auto_increment,
	player_id	        bigint unsigned	not null,
	to_player_id	    bigint unsigned	not null,
	follower_player_id	bigint unsigned	default null,
	retaliate_score	    int 			not null	default 0,
	flag				int unsigned	not null	default 0,
	is_open				boolean			not null	default false,
	create_date			datetime		not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	foreign key (`to_player_id`) references players(`id`), 
	foreign key (`follower_player_id`) references players(`id`)
)
-- query:mgstpp.event_rankings.create
create table if not exists `event_rankings`
(
	id                  bigint unsigned	not null	auto_increment,
	player_id	        bigint unsigned	not null,
	event_id	        int unsigned	not null,
	player_rank		    bigint unsigned	not null default 0,
	player_rank_number	bigint unsigned	not null default 0,
	value		        int 			not null default 0,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	unique key `unique_player_event_rankings_type` (`player_id`, `event_id`)
)
-- query:mgstpp.event_rankings.update_entries
update event_rankings event_ranking
join (
	select
		player_id,
		event_id,
		value,
		rank() over (partition by event_id order by value desc) as new_rank,
		row_number() over (partition by event_id order by value desc) as new_rank_number
	from event_rankings where event_id = {}
) ranked
on event_ranking.player_id = ranked.player_id AND event_ranking.event_id = ranked.event_id
set event_ranking.player_rank = ranked.new_rank,
	event_ranking.player_rank_number = new_rank_number
where event_ranking.player_rank != ranked.new_rank
   or event_ranking.player_rank_number != ranked.new_rank_number
   or event_ranking.player_rank is null
   or event_ranking.player_rank_number is null;
-- query:mgstpp.event_rankings.update_entries_league
update event_rankings event_ranking
join (
	select
		event_rankings.player_id,
		event_rankings.event_id,
        league_grade,
		value,
		rank() over (partition by event_rankings.event_id order by player_records.league_grade desc, value desc) as new_rank,
		row_number() over (partition by event_rankings.event_id order by player_records.league_grade desc, value desc) as new_rank_number
	from event_rankings join player_records on event_rankings.player_id = player_records.player_id where event_rankings.event_id = {}
) ranked
on event_ranking.player_id = ranked.player_id AND event_ranking.event_id = ranked.event_id
set event_ranking.player_rank = ranked.new_rank, 
	event_ranking.player_rank_number = new_rank_number
where event_ranking.player_rank != ranked.new_rank
   or event_ranking.player_rank_number != ranked.new_rank_number
   or event_ranking.player_rank is null
   or event_ranking.player_rank_number is null;
-- query:mgstpp.mgo_characters.create
create table if not exists `mgo_characters`
(
	id						bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	character_index			int unsigned	not null,
	avatar					blob not null,
	loadouts				blob not null,
	loadout_count			int unsigned not null default 0,
	last_loadout			int unsigned not null default 0,
	name					char(32),
	player_class			int unsigned not null default 0,
	player_type				int unsigned  not null default 0,
	legendary				int unsigned  not null default 0,
	prestige				int unsigned  not null default 0,
	xp						int unsigned  not null default 0,
	permanent_unlock_list   int unsigned  not null default 0,
	create_date				datetime	  not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`)
)
-- query:mgstpp.mgo_data.create
create table if not exists `mgo_data`
(
	id							bigint unsigned	not null	auto_increment,
	player_id					bigint unsigned	not null,
	last_character_used			int unsigned default 0 not null,
	bgm_selected				int unsigned default 0 not null,
	gp_coin						int unsigned default 0 not null,
	gp_boost_mag				int unsigned default 0 not null,
	gp_boost_expire				datetime default null,
	rank_xp						int unsigned default 0 not null,
	xp_boost_mag				int unsigned default 0 not null,
	xp_boost_expire				datetime default null,
	reward_category				int unsigned default 0 not null,
	reward_id_a					int unsigned default 0 not null,
	reward_id_b					int unsigned default 0 not null,
	reward_id_c					int unsigned default 0 not null,
	survival_tickets			int unsigned default 0 not null,
	matches_played				int unsigned default 0 not null,
	matches_abandoned			int unsigned default 0 not null,
	matches_started				int unsigned default 0 not null,
	match_settings				tinyblob default null,
	preset_radio				tinyblob default null,
	dlc_flags					int unsigned default 0 not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	unique key `unique_mgo_data_player_id` (`player_id`)
)
-- query:mgstpp.mgo_stats.create
create table if not exists `mgo_stats`
(
	id						bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	stats					blob	not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	unique key `unique_mgo_stat_player_id` (`player_id`)
)
-- query:mgstpp.mgo_titles.create
create table if not exists `mgo_titles`
(
	id						bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	title_id				int unsigned	not null,
	flag					int unsigned	default 0,
	gp						int unsigned	default 0,
	date					datetime	not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	unique key `unique_mgo_titles_player_id_title_id` (`player_id`, `title_id`)
)
-- query:mgstpp.mgo_color_purchases.create
create table if not exists `mgo_color_purchases`
(
	id						bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	category				int unsigned	not null,
	item_id					int unsigned	not null,
	color_id				int unsigned	not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	unique key `unique_mgo_color_purchase_player_id_gear_id_color_id` (`player_id`, `item_id`, `color_id`)
)
-- query:mgstpp.mgo_item_purchases.create
create table if not exists `mgo_item_purchases`
(
	id						bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	purchase_id				int unsigned	not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`)
)
-- query:mgstpp.shop_purchases.create
create table if not exists `shop_purchases`
(
	id						bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	date					datetime not null,
	expire_date				datetime not null,
	event_type				int unsigned not null default 0,
	item_quantity			int unsigned not null default 0,
	item_type				int unsigned not null default 0,
	param1					int unsigned not null default 0,
	coin_quantity			int unsigned not null default 0,
	remaining_coin			int unsigned not null default 0,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`)
)
-- query:mgstpp.combat_deployments.create
create table if not exists `combat_deployments`
(
	id						bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	mission_id				int unsigned not null,
	deployment_info			blob default null,
	is_win					boolean not null,
	start_date				datetime not null,
	end_date				datetime not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	unique key `unique_mission_id` (`player_id`, `mission_id`)
)
-- query:mgstpp.variables.create
create table if not exists `variables`
(
	id						bigint unsigned	not null	auto_increment,
	variable_name			varchar(256) 	not null	unique,
	variable_value			json			not null,
	primary key (`id`)
)
-- query:mgstpp.pf_leagues.create
create table if not exists `pf_leagues`
(
	id						bigint unsigned	not null	auto_increment,
	type					int unsigned not null default 0,
	state					int unsigned not null default 0,
	start_date				datetime not null,
	end_date				datetime not null,
	primary key (`id`)
)
-- query:mgstpp.pf_brackets.create
create table if not exists `pf_brackets`
(
	id						bigint unsigned	not null	auto_increment,
	league_id				bigint unsigned	not null,
	state					int unsigned	not null default 0,
	primary key (`id`),
	foreign key (`league_id`) references pf_leagues(`id`)
)
-- query:mgstpp.pf_competitors.create
create table if not exists `pf_competitors`
(
	id						bigint unsigned	not null	auto_increment,
	league_id				bigint unsigned	not null,
	bracket_id				bigint unsigned	not null,
	player_id				bigint unsigned	not null,
	bracket_rank			int unsigned not null default 0,
	bracket_rank_prev		int unsigned not null default 0,
	victory_points			int unsigned not null default 0,
	win						int unsigned not null default 0,
	narrow_win				int unsigned not null default 0,
	attack_win				int unsigned not null default 0,
	defense_win				int unsigned not null default 0,
	lose					int unsigned not null default 0,
	narrow_lose				int unsigned not null default 0,
	attack_lose				int unsigned not null default 0,
	defense_lose			int unsigned not null default 0,
	primary key (`id`),
	foreign key (`league_id`) references pf_leagues(`id`),
	foreign key (`bracket_id`) references pf_brackets(`id`),
	foreign key (`player_id`) references players(`id`)
)
-- query:mgstpp.pf_battles.create
create table if not exists `pf_battles`
(
	id						bigint unsigned	not null	auto_increment,
	league_id				bigint unsigned	not null,
	bracket_id				bigint unsigned	not null,
	section					int unsigned	not null,
	attacker_id				bigint unsigned	not null,
	defender_id				bigint unsigned	not null,
	attacker_points			int not null default 0,
	defender_points			int not null default 0,
	attacker_buff			int unsigned not null default 0,
	defender_buff			int unsigned not null default 0,
	attacker_level			int unsigned not null default 0,
	defender_level			int unsigned not null default 0,
	attacker_capability		int unsigned not null default 0,
	defender_capability		int unsigned not null default 0,
	attacker_durability		int unsigned not null default 0,
	defender_durability		int unsigned not null default 0,
	attacker_grade			int unsigned not null default 0,
	defender_security		int unsigned not null default 0,
	attacker_staff			int unsigned not null default 0,
	defender_staff			int unsigned not null default 0,
	attacker_nuclear		int unsigned not null default 0,
	defender_nuclear		int unsigned not null default 0,
	winner_state			int unsigned not null default 0,
	date					datetime not null,
	primary key (`id`),
	foreign key (`bracket_id`) references pf_brackets(`id`),
	foreign key (`attacker_id`) references players(`id`),
	foreign key (`defender_id`) references players(`id`)
)
-- query:mgstpp.pf_applications.create
create table if not exists `pf_applications`
(
	id						bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	league_id				bigint unsigned	default null,
	read_state				int unsigned	not null default 0,
	date					datetime not null,
	primary key (`id`),
	foreign key (`player_id`) references players(`id`),
	foreign key (`league_id`) references pf_leagues(`id`)
)
-- query:mgstpp.steam_users.create
create table if not exists `steam_users`
(
	id						bigint unsigned	not null	auto_increment,
	account_id				bigint unsigned	not null	 unique,
	auth_token				char(32)		default null unique,
	expire_date				datetime not null,
	primary key (`id`)
)
-- query:mgstpp.challenge_task_orders.create
create table if not exists `challenge_task_orders`
(
	order_id				bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	task_id					int unsigned not null,
	status					int unsigned not null default 0,
	expire_date				datetime not null,
	primary key (`order_id`),
	foreign key (`player_id`) references players(`id`)
)
-- query:mgstpp.fob_deploy_assists.create
create table if not exists `fob_deploy_assists`
(
	deploy_assist_id		bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	fob_id					bigint unsigned	not null,
	cluster_index			int unsigned not null,
	damage_values			varchar(64),
	expire_date				datetime not null,
	is_used					boolean not null default 0,
	primary key (`deploy_assist_id`),
	foreign key (`player_id`) references players(`id`),
	foreign key (`fob_id`) references fobs(`id`)
)
-- query:mgstpp.fob_prisoners.create
create table if not exists `fob_prisoners`
(
	prisoner_id				bigint unsigned	not null	auto_increment,
	attacker_id				bigint unsigned	not null,
	owner_id				bigint unsigned,
	rescuer_id				bigint unsigned	default null,
	prisoner_state			int unsigned not null,
	staff_param				varchar(64) not null,
	capture_date			datetime not null,
	primary key (`prisoner_id`),
	foreign key (`attacker_id`) references players(`id`),
	foreign key (`owner_id`) references players(`id`),
	foreign key (`rescuer_id`) references players(`id`)
)
-- query:mgstpp.personal_messages.create
create table if not exists `personal_messages`
(
	message_id				bigint unsigned	not null	auto_increment,
	sender_id				bigint unsigned,
	receiver_id				bigint unsigned not null,
	message_state			int unsigned not null,
	message_mode			int unsigned not null,
	message_text			varchar(4096) not null,
	message_title			varchar(4096) not null,
	message_date			datetime not null,
	primary key (`message_id`),
	foreign key (`sender_id`) references players(`id`),
	foreign key (`receiver_id`) references players(`id`)
)
-- query:mgstpp.point_exchanges.create
create table if not exists `point_exchanges`
(
	exchange_id				bigint unsigned	not null	auto_increment,
	player_id				bigint unsigned	not null,
	exchange_mode			int unsigned	not null,
	exchange_common_value	int unsigned	not null,
	exchange_type			int unsigned	not null,
	exchange_unique_id		int unsigned	not null,
	expire_date				datetime not null,
	primary key (`exchange_id`),
	foreign key (`player_id`) references players(`id`)
)
-- query:mgstpp.fob_events.create
create table if not exists `fob_events`
(
	event_id			bigint unsigned	not null	auto_increment,
	event_type			varchar(64) not null,
	event_state			int unsigned not null default 0,
	start_date			datetime not null,
	end_date			datetime not null,
	primary key (`event_id`)
)
-- query:mgstpp.online_news.create
create table if not exists `online_news`
(
	info_id					bigint unsigned	not null	auto_increment,
	subject					varchar(4096) default null,
	body					varchar(4096) not null,
	important				boolean not null,
	is_mgo					boolean not null,
	priority				int not null,
	create_date				datetime not null,
	end_date				datetime,
	primary key (`info_id`)
)
-- query:mgstpp.fob_reward_groups.create
create table if not exists `fob_reward_groups`
(
	reward_group_id			bigint unsigned	not null	auto_increment,
	owner_id				bigint unsigned	not null,
	attacker_id				bigint unsigned,
	create_date				datetime not null,
	primary key (`reward_group_id`),
	foreign key (`owner_id`) references players(`id`),
	foreign key (`attacker_id`) references players(`id`)
)
-- query:mgstpp.fob_rewards.create
create table if not exists `fob_rewards`
(
	reward_id				bigint unsigned	not null	auto_increment,
	reward_group_id			bigint unsigned	not null,
	reward_param			varchar(64) not null,
	primary key (`reward_id`),
	foreign key (`reward_group_id`) references fob_reward_groups(`reward_group_id`)
)
